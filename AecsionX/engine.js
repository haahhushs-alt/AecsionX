// Privileged project controller. User programs are never evaluated in this context.
var self=globalThis;
const requests=new Map(),timers=new Map();let seq=0;
const bridge={postMessage(o){
 if(o.op==='ui'){nativePost(JSON.stringify(o),0);return Promise.resolve('ok')}
 return new Promise((ok,bad)=>{const id=++seq;requests.set(id,{ok,bad});nativePost(JSON.stringify(o),id)})
}};
globalThis.axReply=(id,value,error)=>{const cb=requests.get(id);if(cb){requests.delete(id);if(error)cb.bad(Error(error));else cb.ok(value)}};
function setTimeout(cb,delay){const id=++seq;timers.set(id,cb);nativeDelay(id,delay);return id}
function clearTimeout(id){timers.delete(id)}
globalThis.axTimer=id=>{const f=timers.get(id);if(f){timers.delete(id);f()}};
const localStorage={getItem:()=>nativeRead()||null,setItem:(k,v)=>{if(!nativeWrite(v))throw Error('无法写入文件')}};
const abc='ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/';
function btoa(s){
 let out='',bits=0,n=0;for(let i=0;i<s.length;i++){n=(n<<8)|s.charCodeAt(i);bits+=8;while(bits>=6){bits-=6;out+=abc[(n>>>bits)&63]}}
 if(bits)out+=abc[(n<<(6-bits))&63];return out.padEnd(Math.ceil(out.length/4)*4,'=')
}
function atob(s){
 let out='',bits=0,n=0;for(let i=0;i<s.length;i++){let k=abc.indexOf(s[i]);if(k<0)continue;n=(n<<6)|k;bits+=6;if(bits>=8){bits-=8;out+=String.fromCharCode((n>>>bits)&255)}}
 return out
}
class URLSearchParams{
 constructor(obj){this.entries=typeof obj==='string'?obj.split('&').map(pair=>pair.split('=').map(x=>decodeURIComponent(x.replace(/\+/g,' ')))):Object.entries(obj)}
 [Symbol.iterator](){return this.entries[Symbol.iterator]()}
 toString(){return this.entries.map(pair=>pair.map(x=>encodeURIComponent(String(x)).replace(/%20/g,'+')).join('=')).join('&')}
}
const packed=@@ENGINES@@;
const workerCode=@@WORKER@@;
function resourceData(key){
 const data=nativeResource(key);
 if(!data)throw Error('缺少组件 '+key+'，请检查安装包。');
 return data
}
function unpack(s){return fflate.strFromU8(fflate.gunzipSync(Uint8Array.from(atob(s),c=>c.charCodeAt(0))))}
let task=null,model=null;
async function runScript(){
 stop();mode='script';playing=project().id;out='';let p=project(),key=commands[p.kind][2];
 const active=task={};output('运行中…');
 active.timer=setTimeout(()=>{if(task===active)finishScript('已停止等待，后台计算可能仍在结束。')},10000);
 try{
  const job={kind:p.kind,input:p.stdin||'',source:p.files[file]};
  if(['js','ts'].includes(p.kind))key='ts';
  const program=workerCode.pre+'\n'+(key?unpack(resourceData(key)):'')+'\n;\n'+workerCode.main;
  const answer=await send('script',{program,job:JSON.stringify(job)});
  if(task!==active)return;out=answer;finishScript()
 }catch(e){if(task===active)finishScript(e.message)}
}
function finishScript(err){if(!task)return;clearTimeout(task.timer);task=null;if(err)out+='\n'+err;output(err?'已中断':'已完成')}
function stop(){
 clearTimeout(liveTimer);if(task){clearTimeout(task.timer);task=null}
 model=null;mode=playing='';messages=[];panel('','','')
}
function display(snapshot){
 if(!snapshot)return;
 messages=snapshot.notes;
 ui('panel',{kind:'preview',title:messages.length?'预览 · 见日志':'实时交互',tree:snapshot.tree,animated:snapshot.animated,running:false,text:''})
}
function render(reset=false){
 try{
  const next=swiftMachine(project().files,reset?null:model),result=next.refresh();model=next;display(result)
 }catch(err){problem(err)}
}
function problem(err){
 messages=[err.message||String(err)];
 ui('panel',{kind:'preview',title:'检查代码',issue:messages[0],...(!model?{tree:{type:'VStack',path:'root',children:[]}}:{}),running:false,text:''})
}
function run(){
 if(isScript())return runScript();
 if(webProject()){stop();return read('网页项目','本版不内置浏览器。可编辑源码、导出网页 ZIP 或通过 GitHub 打包。')}
 if(mode!=='preview')stop();
 playing=project().id;mode='preview';project().live=true;save();render(true)
}
function edit(v){
 const p=project();if(v.id!==p.id||v.file!==file)return;
 p.files[file]=v.text;save();clearTimeout(liveTimer);
 if(mode==='preview'&&automatic)liveTimer=setTimeout(()=>render(),220)
}

