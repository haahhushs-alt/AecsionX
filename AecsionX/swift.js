// Bounded interpreter for the AecsionX SwiftUI subset. No user source is evaluated as JS.
function swiftMachine(files,previous){
 const state=Object.create(null),initial=Object.create(null),defs=new Map(),warnings=new Set(),actions=new Map();
 let nodeCount=0, modal=null, budget=0,serial=0,depth=0,nav=[],logs=[],animated=false;
 const own=(a,k)=>Object.hasOwn(a,k);
 const fail=(t,m)=>{throw Error((t?.line?'第 '+t.line+' 行 · ':'')+m)};
 const tick=()=>{if(++budget>30000)fail(null,'本次计算过多，请缩小循环范围')};
 function lex(s){
  if(s.length>160000)fail(null,'单个预览文件上限 16 万字符');
  const root=[],stack=[],pair={'(':')','[':']','{':'}'};let a=root,i=0,line=1;
  const re=/\s+|\/\/[^\n]*|\/\*[\s\S]*?\*\/|(?:[$@])?[\p{L}_][\p{L}\p{N}_]*|\$[0-9]+|\d[\d_]*(?:\.\d+)?|\.\.\.|\.\.<|->|==|!=|<=|>=|&&|\|\||\?\?|\?\.|[+\-*/%]=|./uy;
  while(i<s.length){
   let v,start=i;
   if(s[i]==='"'){
    i++;let level=0;
    while(i<s.length){
      const c=s[i++];
      if(c==='\\'){if(s[i]==='(')level++;i++;continue}
      if(level&&c==='(')level++;
      else if(level&&c===')')level--;
      else if(c==='"'&&!level)break
    }
    if(s[i-1]!=='"'||i===start+1||level)fail({line},'字符串尚未结束');v=s.slice(start,i)
   }else{re.lastIndex=i;let m=re.exec(s);if(!m)fail({line},'无法识别的字符');v=m[0];i=re.lastIndex}
   let t={v,line};line+=(v.match(/\n/g)||[]).length;
   if(/^\s|^\/\/|^\/\*/.test(v))continue;
   if(own(pair,v)){if(stack.length>65)fail(t,'嵌套层数过多');stack.push([a,pair[v],t]);a.push(t);a=t.a=[]}
   else if(')]}'.includes(v)){const last=stack.pop();if(!last||last[1]!==v)fail(t,'括号不匹配');a=last[0];last[2].end=line}
   else a.push(t)
  }
  if(stack.length)fail(stack.at(-1)[2],'括号尚未闭合');
  return root
 }
 const v=(a,i)=>a[i]?.v;
 const split=(a,key=',')=>{let r=[[]];for(let x of a)x.v===key?r.push([]):r.at(-1).push(x);return r.filter(x=>x.length)};
 const end=(a,i)=>{let j=i;for(;j<a.length;j++)if(v(a,j)===';'||j>i&&a[j].line>(a[j-1].end||a[j-1].line)&&!['.','else'].includes(v(a,j))&&!['=',',','+','-','? ',':'].includes(v(a,j-1)))break;return j};
 const ident=x=>/^[\p{L}_$]/u.test(x||'');
 const env=parent=>Object.create(parent||null);
 const truth=x=>typeof x==='boolean'?x:!!x;
 const text=x=>x==null?'nil':Array.isArray(x)?'['+x.map(text).join(', ')+']':typeof x==='object'?x.label||'':String(x);
 const limited=x=>{if((typeof x==='string'&&x.length>20000)||(Array.isArray(x)&&x.length>500))fail(null,'字符串或数组过长');return x};
 const vars=(a,e)=>split(a||[]).map(x=>{const labeled=v(x,1)===':';return {key:labeled?v(x,0):'',val:expr(labeled?x.slice(2):x,e)}});
 const find=(args,k,d)=>args.find(x=>x.key===k)?.val??d;
 const first=args=>args[0]?.val;
 function interpolate(s,e){
   let r='';for(let i=1;i<s.length-1;i++){
    if(s[i]!=='\\'){r+=s[i];continue}
    const c=s[++i];if(c!=='('){r+=({n:'\n',t:'\t',r:'\r'})[c]??c;continue}
    const start=i+1;let level=1;while(level&&i<s.length){i++;if(s[i]==='(')level++;if(s[i]===')')level--}
    let args=vars(lex(s.slice(start,i)),e),val=first(args),format=find(args,'specifier','');
    const digits=/^\%\.(\d)f$/.exec(format);
    r+=digits?Number(val).toFixed(+digits[1]):text(val)
   }return limited(r)
 }
 function call(k,args,e,t){
   const a=args.map(x=>x.val),x=a[0];
   switch(k){
    case 'String':case 'LocalizedStringKey':return text(x??'');
    case 'Int':return Number.isFinite(+x)?Math.trunc(+x):null;
    case 'Float':case 'CGFloat':case 'Double':return Number.isFinite(+x)?Number(x):null;
    case 'Bool':return truth(x);case 'Array':return Array.isArray(x)?x:[];
    case 'min':return Math.min(...a);case 'max':return Math.max(...a);case 'abs':return Math.abs(x);
    case 'pow':return Math.pow(...a);case 'sqrt':return Math.sqrt(x);case 'round':return Math.round(x);
    case 'print':logs.push(a.map(text).join(' '));if(logs.length>60)logs.shift();return null;
    case 'Color':case 'Image':case 'Text':return x;
   }
   if(typeof e[k]==='function')return e[k](...a);
   fail(t,'暂不支持函数 '+k)
 }
 function op(k,l,r,t){
   switch(k){
    case '+':return limited(Array.isArray(l)?l.concat(r):l+r);case '-':return l-r;case '*':return l*r;
    case '/':if(r===0)fail(t,'除数不能为零');return l/r;
    case '%':return l%r;case '==':return l===r;case '!=':return l!==r;
    case '>':return l>r;case '<':return l<r;case '>=':return l>=r;case '<=':return l<=r;
    case '&&':return l&&r;case '||':return l||r;case '??':return l??r;
    case '...':case '..<':{
     const length=Math.floor(r-l)+(k==='...'?1:0);
     if(!Number.isFinite(length)||length<0||length>300)fail(t,'范围限 0 到 300 项');
     return Array.from({length},(_,i)=>l+i)
    }
   }
 }
 const prec={'??':1,'||':2,'&&':3,'==':4,'!=':4,'<':4,'>':4,'<=':4,'>=':4,'...':5,'..<':5,'+':6,'-':6,'*':7,'/':7,'%':7};
 function expr(a,e){
  if(!a?.length)return null;
  let i=0;
  function parse(min=0,skip=false){
   tick();let t=a[i++],k=t?.v,x;if(!k)fail(a.at(-1),'缺少表达式');
   if(['!','-','+'].includes(k)){let q=parse(8,skip);x=k==='!'?!q:k==='-'?-q:+q}
   else if(k==='(')x=skip?null:expr(t.a,e);
   else if(k==='['){
    if(v(a,i)==='('&&!a[i].a.length){i++;x=[]}
    else x=skip?null:split(t.a).map(b=>expr(b,e))
   }
   else if(k.startsWith('"'))x=skip?'':interpolate(k,e);
   else if(/^[0-9]/.test(k))x=+k.replaceAll('_','');
   else if(k==='true'||k==='false'||k==='nil')x=k==='nil'?null:k==='true';
   else if(k==='.') {x=v(a,i++);if(v(a,i)==='('){let b=a[i++];if(!skip&&x==='system')x=find(vars(b.a,e),'size',17)}}
   else if(k==='\\'){i+=2;x='self'}
   else if(k.startsWith('$')&&!/^\$\d/.test(k))x={binding:k.slice(1)};
   else if(v(a,i)==='('){let b=a[i++];x=skip?null:call(k,vars(b.a,e),e,t)}
   else if(k==='self'||k==='Color'||k==='Font'||k==='Alignment')x=k;
   else if(k in e)x=skip?null:e[k];
   else if(!skip)fail(t,'找不到变量 '+k);
   for(;;){
    const key=v(a,i);
    if(key==='['){const b=a[i++];if(!skip&&Array.isArray(x))x=x[expr(b.a,e)];continue}
    if(key==='.'||key==='?.'){
     i++;let prop=v(a,i++),b=v(a,i)==='('?a[i++]:null;if(skip)continue;
     let params=b?vars(b.a,e):[],arg=first(params);
     if(x==='self')x=e[prop];
     else if(x==='Color'||x==='Font'||x==='Alignment')x=prop==='system'?find(params,'size',17):prop;
     else if(prop==='count')x=Array.from(x??[]).length;
     else if(prop==='isEmpty')x=!x?.length;
     else if(prop==='first'||prop==='last')x=x?.at(prop==='first'?0:-1);
     else if(prop==='uppercased')x=text(x).toUpperCase();
     else if(prop==='lowercased')x=text(x).toLowerCase();
     else if(prop==='contains')x=x?.includes(arg);
     else if(prop==='hasPrefix')x=text(x).startsWith(arg);
     else if(prop==='hasSuffix')x=text(x).endsWith(arg);
     else if(prop==='joined')x=x.join(arg??'');
     else if(prop==='rounded')x=Math.round(x);
     else if(prop==='description')x=text(x);
     else if(prop==='indices')x=Array.from(x,(_,i)=>i);
     else if(prop==='reversed')x=Array.from(x).reverse();
     else if(!['bold','italic','weight','monospaced','opacity','linear','easeInOut'].includes(prop))fail(t,'暂不支持属性 .'+prop);
     continue
    }
    if(key==='!'&&v(a,i+1)!=='='){i++;continue}
    if(key==='?'&&min===0){
     i++;const y=parse(0,skip||!x);if(v(a,i++)!==':')fail(t,'三元表达式缺少 :');
     const n=parse(0,skip||!!x);x=x?y:n;continue
    }
    if(!own(prec,key)||prec[key]<min)break;
    i++;const r=parse(prec[key]+1,skip||key==='&&'&&!x||key==='||'&&!!x||key==='??'&&x!=null);
    if(!skip)x=op(key,x,r,t)
   }
   return x
  }
  const result=parse();if(i<a.length)fail(a[i],'暂不支持的表达式 '+v(a,i));return result
 }
 function branch(a,i,e){
  let j=i+1;while(j<a.length&&v(a,j)!=='{')j++;
  if(!a[j])fail(a[i],'if 缺少代码块');
  let yes=expr(a.slice(i+1,j),e),block=yes?a[j].a:[],next=j+1;
  if(v(a,next)==='else'){
    if(v(a,next+1)==='if'){const other=branch(a,next+1,e);if(!yes)block=other.block;next=other.next}
    else {if(!yes)block=a[next+1]?.a||[];next+=2}
  }return {block,next}
 }
 function selectCase(a,i,e){
   const j=a.findIndex((t,n)=>n>i&&t.v==='{');if(j<0)fail(a[i],'switch 缺少代码块');
   const key=expr(a.slice(i+1,j),e),body=a[j].a;
   for(let idx=0;idx<body.length;){
    const header=idx++;while(idx<body.length&&v(body,idx)!==':')idx++;
    const cases=body.slice(header+1,idx);let start=++idx;
    while(idx<body.length&&!['case','default'].includes(v(body,idx)))idx++;
    if(v(body,header)==='default'||split(cases).some(x=>expr(x,e)===key))return {block:body.slice(start,idx),next:j+1}
   }return {block:[],next:j+1}
 }
 function put(e,k,value,t){
  let target=e;while(target&&!own(target,k))target=Object.getPrototypeOf(target);
  if(!target)fail(t,'未声明 '+k);
  target[k]=limited(value)
 }
 function execute(a,e){
  for(let i=0;i<a.length;){
   tick();let t=a[i],k=t.v;if(k===';'){i++;continue}
   if(k==='if'||k==='switch'){const b=(k==='if'?branch:selectCase)(a,i,e);let r=execute(b.block,env(e));i=b.next;if(r)return r;continue}
   if(k==='withAnimation'){i++;if(v(a,i)==='(')i++;animated=true;execute(a[i++]?.a||[],env(e));continue}
   if(k==='for'&&v(a,i+2)==='in'){
    const j=a.findIndex((x,z)=>z>i&&x.v==='{');if(j<0)fail(t,'for 缺少代码块');
    const list=expr(a.slice(i+3,j),e);if(!Array.isArray(list))fail(t,'for 需要数组或范围');
    for(const val of list){const local=env(e);local[v(a,i+1)]=val;execute(a[j].a,local)}
    i=j+1;continue
   }
   let j=end(a,i),stmt=a.slice(i,j);i=j;
   if(k==='return')return {value:expr(stmt.slice(1),e)};
   if(k==='let'||k==='var'){e[v(stmt,1)]=expr(stmt.slice(stmt.findIndex(x=>x.v==='=')+1),e);continue}
   if(k==='self'&&v(stmt,1)==='.'){stmt=stmt.slice(2);k=v(stmt,0)}
   const kind=v(stmt,1),method=v(stmt,2);
   if(['=','+=','-=','*=','/=','%='].includes(kind)){
    const rhs=expr(stmt.slice(2),e);put(e,k,kind==='='?rhs:op(kind[0],e[k],rhs,t),t)
   }else if(kind==='.'&&method==='toggle')put(e,k,!e[k],t);
   else if(kind==='.'&&Array.isArray(e[k])){
    const vals=[...e[k]],p=vars(stmt[3]?.a,e);
    if(method==='append')vals.push(first(p));else if(method==='removeAll')vals.length=0;
    else if(method==='removeLast')vals.pop();else if(method==='removeFirst')vals.shift();
    else if(method==='remove')vals.splice(first(p),1);else if(method==='insert')vals.splice(find(p,'at',0),0,first(p));
    else if(method==='sort')vals.sort();else fail(t,'不支持数组操作 '+method);
    put(e,k,vals,t)
   }else if(kind==='['&&v(stmt,2)==='='&&Array.isArray(e[k])){
    const vals=[...e[k]],index=expr(stmt[1].a,e);if(!Number.isInteger(index)||index<0||index>=vals.length)fail(t,'下标越界');
    vals[index]=expr(stmt.slice(3),e);put(e,k,vals,t)
   }else{const result=expr(stmt,e);if(i===a.length)return {value:result}}
  }
 }


 const supported=new Set('VStack HStack ZStack LazyVStack LazyHStack ScrollView Group List Form Section NavigationStack NavigationView NavigationLink Text Label Image Button Toggle Picker Slider Stepper TextField SecureField TextEditor ProgressView Divider Spacer EmptyView Circle Rectangle RoundedRectangle Capsule Color Link'.split(' '));
 for(const [file,src] of Object.entries(files)){
  if(!file.endsWith('.swift'))continue;
  try{
   const tokens=lex(src);
   for(let i=0;i<tokens.length;i++)if(v(tokens,i)==='struct'){
    const body=tokens.slice(i+2).find(t=>t.v==='{')?.a;if(!body)continue;
    let spec={props:[],fns:new Map(),body:null},wrapper='';
    for(let j=0;j<body.length;j++){
     let name=v(body,j+1),type=v(body,j);
     if(type.startsWith('@')){wrapper=type;continue}
     if(type==='func'&&v(body,j+2)==='('){
      const b=body.slice(j+3).find(t=>t.v==='{');if(b)spec.fns.set(name,{body:b.a,args:split(body[j+2].a).map(q=>v(q,q.findIndex(t=>t.v===':')-1))});continue
     }
     if(type!=='var'&&type!=='let')continue;
     let n=j+2;while(n<body.length&&!['=','{',';','var','let','func'].includes(v(body,n))&&!v(body,n).startsWith('@'))n++;
     if(v(body,n)==='{'){
      if(name==='body')spec.body=body[n].a;
      else spec.props.push({name,computed:body[n].a})
     }else spec.props.push({name,wrapper,value:v(body,n)==='='?body.slice(n+1,end(body,n+1)):[]});
     wrapper=''
    }
    if(spec.body&&spec.body.some(x=>supported.has(x.v)||/^[A-Z]/.test(x.v)))defs.set(v(tokens,i+1),spec)
   }
   if(!defs.size&&!src.includes('struct')&&tokens.length)defs.set('ContentView',{props:[],fns:new Map(),body:tokens})
  }catch(err){throw Error(file+' · '+err.message)}
 }
 const root=defs.has('ContentView')?'ContentView':[...defs.keys()].find(k=>!defs.get(k).body.some(x=>x.v==='WindowGroup'));
 if(!root)fail(null,'找不到 ContentView 的 body');
 function component(name,args,parent,path){
  tick();if(++depth>26)fail(null,'视图嵌套过深');const spec=defs.get(name),e=env(null);e.dismiss=()=>{if(nav.length)nav.pop()};
  for(const [key,f] of spec.fns)e[key]=(...values)=>{tick();const local=env(e);f.args.forEach((k,i)=>local[k]=values[i]);return execute(f.body,local)?.value};
  for(const p of spec.props){
   const k=p.name,sid=path+'.'+k;
   if(p.computed){Object.defineProperty(e,k,{get:()=>execute(p.computed,env(e))?.value});continue}
   const arg=find(args,k,undefined);
   if(p.wrapper==='@Binding'&&arg?.binding){
    Object.defineProperty(e,k,{get:()=>parent[arg.binding],set:b=>put(parent,arg.binding,b)});continue
   }
   if(p.wrapper==='@State'){
    if(!own(initial,sid)){
     const start=expr(p.value,e);initial[sid]=start;
     state[sid]=previous&&JSON.stringify(previous.initial[sid])===JSON.stringify(start)?previous.state[sid]:start
    }
    Object.defineProperty(e,k,{get:()=>state[sid],set:b=>state[sid]=b})
   }else e[k]=arg??expr(p.value,e)
  }
  const items=views(spec.body,e,path);depth--;return items
 }
 const fonts={largeTitle:34,title:28,title2:22,title3:20,headline:17,body:17,subheadline:15,callout:16,caption:12,caption2:11,footnote:13};
 const event=(fn)=>{const id=String(++serial);actions.set(id,fn);return id};
 function mods(a,i,node,e){
  while(v(a,i)==='.'){
   i++;const m=v(a,i++);let raw=v(a,i)==='('?a[i++].a:[],closure=v(a,i)==='{'?a[i++].a:null;
   if(m==='onTapGesture'){node.tap=event(()=>execute(closure||[],env(e)));continue}
   if(m==='animation'||m==='transition'){node.animate=true;animated=true;continue}
   if(m==='onAppear'){let id='appear:'+node.path;if(!state[id]){state[id]=true;execute(closure||[],env(e));rerender=true}continue}
   try{
    const args=vars(raw,e),x=first(args),num=Number(x);
    switch(m){
     case 'tag':node.tag=x;break;
     case 'pickerStyle':break;
     case 'sheet':case 'fullScreenCover':case 'alert':{
       const key=find(args,'isPresented')?.binding;
       if(key&&e[key]&&closure)modal={key,e,closure,title:m==='alert'?text(x):''};
       if(v(a,i)==='message'&&v(a,i+1)===':'){if(modal)modal.message=a[i+2]?.a;i+=3}
       break
     }
     case 'font':node.size=fonts[x]||+x||17;if(x==='headline'||raw.some(t=>/bold/i.test(t.v)))node.bold=true;break;
     case 'bold':case 'fontWeight':node.bold=m==='bold'?x!==false:x!=='regular';break;
     case 'italic':node.italic=true;break;
     case 'foregroundStyle':case 'foregroundColor':case 'tint':case 'accentColor':node.color=text(x);break;
     case 'background':node.bg=text(x);break;
     case 'padding':node.pad=Number.isFinite(+args.at(-1)?.val)?+args.at(-1).val:16;break;
     case 'cornerRadius':node.radius=num;break;
     case 'frame':node.w=find(args,'width',0);node.h=find(args,'height',0);node.fillWidth=find(args,'maxWidth','')==='infinity';break;
     case 'opacity':node.opacity=num;break;
     case 'scaleEffect':node.scale=num;break;
     case 'rotationEffect':node.angle=Number(raw.find(t=>t.v==='(')?.a[0]?.v)||0;break;
     case 'buttonStyle':node.style=x;break;
     case 'fill':node.bg=text(x);break;
     case 'disabled':node.disabled=!!x;break;
     case 'navigationTitle':node.heading=text(x);break;
     case 'multilineTextAlignment':node.align=x;break;
     case 'hidden':node.opacity=0;break;
     case 'textFieldStyle':case 'listStyle':case 'controlSize':case 'resizable':case 'scaledToFit':case 'monospacedDigit':case 'labelsHidden':break;
     default:warnings.add('未应用 .'+m)
    }
   }catch(err){warnings.add('.'+m+' · '+err.message)}
  }return i
 }
 function views(a,e,path){
  if(++depth>50)fail(null,'层级过深');const result=[];
  for(let i=0;i<a.length;){
   tick();let t=a[i++],k=t.v;if([';','return'].includes(k))continue;
   let key=path+'/'+i;
   if(k==='if'||k==='switch'){let b=(k==='if'?branch:selectCase)(a,i-1,e);i=b.next;result.push(...views(b.block,env(e),key));continue}
   if(k==='let'||k==='var'){let j=end(a,i-1);execute(a.slice(i-1,j),e);i=j;continue}
   if(!ident(k))fail(t,'预期视图名称，遇到 '+k);
   let raw=v(a,i)==='('?a[i++].a:[],block=v(a,i)==='{'?a[i++].a:null;
   if(k==='ForEach'){
    const items=expr(split(raw)[0],e);if(!Array.isArray(items)||!block)fail(t,'ForEach 需要数组或范围');
    const param=v(block,1)==='in'?v(block,0):'$0';
    items.forEach((val,index)=>{const local=env(e);local[param]=val;result.push(...views(param==='$0'?block:block.slice(2),local,key+'.'+index))});
    continue
   }
   const parts=split(raw),action=parts.find(x=>v(x,0)==='action'),dest=parts.find(x=>v(x,0)==='destination');
   let args=parts.filter(x=>x!==action&&x!==dest&&!['id','in'].includes(v(x,0))).map(x=>vars(x,e)[0]);
   const x=first(args),y=find(args,'value',null);
   if(++nodeCount>480)fail(t,'同时显示的视图不能超过 480 个');
   let node={type:k,path:key,children:[],text:typeof x==='string'||typeof x==='number'?text(x):''};
   if(defs.has(k)){node.type='Group';node.children=component(k,args,e,key)}
   else if(!supported.has(k)){warnings.add('第 '+t.line+' 行 · 暂不支持 '+k);node.type='Text';node.text='暂不支持 '+k;node.color='secondary'}
   else if(k==='Button'||k==='NavigationLink'){
    let label=action||dest?block:null;
    if(v(a,i)==='label'&&v(a,i+1)===':'){i+=2;label=a[i++]?.a}
    if(label)node.children=views(label,env(e),key);
    if(k==='Button'){
     const body=action?(action[2]?.a||[action[2],{v:'(',a:[]}]):block;
     node.tap=event(()=>execute(body||[],env(e)))
    }else{
     const body=dest?dest.slice(2):block;
     node.tap=event(()=>{if(nav.length<12)nav.push({body:body||[],e,key})})
    }
   }else if(['Toggle','Picker','Slider','Stepper','TextField','SecureField','TextEditor'].includes(k)){
    const binding=args.find(o=>o.val?.binding)?.val.binding;
    if(!binding||!(binding in e))fail(t,k+' 需要有效的 $变量');
    node.value=e[binding];const range=parts.find(q=>v(q,0)==='in');
    node.min=0;node.max=k==='Slider'?1:100;node.step=find(args,'step',k==='Slider'?0:1);
    if(range){const mid=range.findIndex(q=>q.v==='...'||q.v==='..<');if(mid>=0){node.min=expr(range.slice(2,mid),e);node.max=expr(range.slice(mid+1),e)}}
    if(k==='Picker'){
     let options=views(block||[],env(e),key);
     node.choices=options.map(x=>x.text||'选项');if(node.choices.length>24||!node.choices.length)fail(t,'Picker 支持 1 至 24 项');
     const tags=options.map((x,i)=>x.tag??i);node.value=tags.indexOf(e[binding]);
     node.change=event(idx=>put(e,binding,tags[idx],t))
    }else node.change=event(value=>put(e,binding,value,t))
   }else if(k==='Image'||k==='Label')node.icon=find(args,'systemName',find(args,'systemImage',x));
   else if(k==='ProgressView'){node.value=y==null?-1:+y/Number(find(args,'total',1)||1);if(args[0]?.key)node.text=''}
   else if(k==='Color'){node.type='Rectangle';if(v(a,i)==='.') {node.bg=v(a,i+1);i+=2}else node.bg=x}
   else if(block){node.spacing=find(args,'spacing',10);node.align=find(args,'alignment','center');node.children=views(block,env(e),key)}
   i=mods(a,i,node,e);if(node.type!=='EmptyView')result.push(node);
   if(result.length>350)fail(t,'单组视图过多')
  }depth--;return result
 }
 let rerender=false;
 function render(){
  depth=0;nodeCount=0;serial=0;actions.clear();rerender=false;modal=null;
  let children=component(root,[],null,root);
  if(nav.length){
   let top=nav.at(-1);
   children=[{type:'Button',path:'back',text:'‹ 返回',tap:event(()=>nav.pop()),children:[]},...views(top.body,env(top.e),top.key+'/dest')]
  }
  if(modal){
   const m=modal,local=env(m.e);
   local.dismiss=()=>put(m.e,m.key,false);
   children=[{type:'Button',path:'dismiss',text:'关闭',tap:event(local.dismiss),children:[]}];
   if(m.title)children.push({type:'Text',path:'alert',size:22,bold:true,text:m.title,children:[]});
   if(m.message)children.push(...views(m.message,local,'message'));
   const content=views(m.closure,local,'presented');
   if(m.title)for(const x of content)if(x.tap){const old=actions.get(x.tap);actions.set(x.tap,v=>{old(v);local.dismiss()})}
   children.push(...content)
  }
  if(rerender)return render();
  return {tree:{type:'VStack',path:'root',children,spacing:12},notes:[...warnings,...logs],animated}
 }
 function refresh(){budget=0;animated=false;warnings.clear();return render()}
 function interact(id,value){
  budget=0;animated=false;const fn=actions.get(String(id));if(!fn)return;
  const saved={...state};try{fn(value);return render()}catch(err){Object.assign(state,saved);render();throw err}
 }
 return {state,initial,refresh,interact}
}

