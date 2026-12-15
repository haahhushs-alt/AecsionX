const ext=n=>n.split('.').pop(), webProject=()=>project().kind==='html';
let file,mode='',out='',playing='',liveTimer,messages=[],buildLog='',deviceCode='',automatic=true;
const ui=(type,props={})=>send('ui',{type,...props});
const toast=text=>ui('notice',{text:String(text)});
const row=(title,action,icon='chevron.right',detail='',selected=false)=>({title,action,icon,detail,selected});
const list=(title,rows)=>ui('list',{title,rows:rows.filter(Boolean)});
const ask=(title,action,text='',fields=[],danger=false)=>ui('ask',{title,action,text,fields,danger});
const read=(title,text)=>ui('read',{title,text});
const save=()=>{try{localStorage.setItem('RunIPA1',JSON.stringify(db));return true}catch{toast('存储不足，请立即导出备份');return false}};
function rows(){
 return Object.keys(project().files).map(n=>row(n,'file:'+n,n.endsWith('.swift')?'swift':'doc.text','',file===n))
}
function projectsMenu(){
 return [...db.list.map((p,i)=>row(p.name,'switch:'+i,'folder',languages[p.kind],db.at===i)),
  row('新建项目','new','plus'),row('导入文件或项目','import','square.and.arrow.down')];
}
function state(reload=false){
 let p=project();ui('state',{id:p.id,name:p.name,file,kind:p.kind,language:languages[p.kind],font:db.font,theme:db.theme,
  automatic,lines:db.lines!==false,projects:projectsMenu(),rows:rows(),...(reload?{source:p.files[file]}:{})})
}
function open(f,reset=false){
 const p=project();file=f||p.last||Object.keys(p.files)[0];if(!Object.hasOwn(p.files,file))file=Object.keys(p.files)[0];
 p.last=file;save();
 if(reset||p.id!==playing||isScript()){stop();state(true);if(p.live===true&&p.kind==='swift')run()}
 else {state(true);if(mode==='preview'&&reset===null)run()}
}
function add(p,live=false){validate(p);db.at=db.list.push({...snapshot(p),id:uid(),live})-1;open(null,true)}
function changeFile(n,s='',rename=false){
 const p=project();
 if(!validName(n,p.kind)||Object.keys(p.files).some(v=>v.toLowerCase()===n.toLowerCase())||!rename&&Object.keys(p.files).length>=80)throw Error('请检查文件名、扩展名和重名。');
 if(rename)delete p.files[file];p.files[n]=s;open(n,null)
}
function panel(kind,title,text='',running=false){ui('panel',{kind,title,text,running})}
function output(title){panel('script',title,out,!!task)}
function showConsole(){if(mode!=='build')stop();mode='build';jobUI(activeJob)}
function log(t){buildLog=(buildLog+new Date().toLocaleTimeString()+'  '+t+'\n').slice(-60000);if(mode==='build')jobUI(activeJob)}
function showState(t){if(mode==='build')panel('build',t,buildLog)}
function jobUI(j){activeJob=j;if(mode==='build')panel('build',j?j.name+' · '+j.state:'构建控制台',buildLog||'暂时没有构建日志。')}
function closeModal(){authID++;deviceCode='';ui('closeAuth')}
function accountUI(){state()}
function cloud(problem=''){
 
 list(account?'GitHub · '+account:'连接 GitHub',account?[
 row('构建记录','history','clock'),row('授权管理',limitedRepo?'keys':'revoke','key'),row('退出登录','logout','rectangle.portrait.and.arrow.right')]:[
 problem&&row(String(problem),'device','exclamationmark.triangle'),row('使用 GitHub 登录','device','person.crop.circle','使用 OAuth App 的公开 Client ID'),
 row('登记 OAuth App','register','plus.circle','名称填 AecsionX，主页和回调可填个人 GitHub 主页。开启 Enable Device Flow 并保存。'),
 row('查看已登记的应用','developers','gearshape'),row('连接专用仓库','single','lock','使用仅限定于 RunIPA-Cloud 的令牌')])
}
function singleRepo(problem=''){
 
 list('连接专用仓库',[problem&&row(String(problem),'useKey','exclamationmark.triangle'),row('1. 创建 RunIPA-Cloud','newCloud','folder.badge.plus','建个人私有仓库，勾选 Add README。已有专用仓库可跳过。'),
 row('2. 生成细粒度令牌','newKey','key','只选 RunIPA-Cloud，给 Actions、Contents、Workflows 读写权限。'),
 row('3. 粘贴令牌并连接','useKey','lock.shield','只在系统密码框输入。令牌仅在本次会话保留。')])
}
function verification(){ask('确认 GitHub 登录','verify','设备码  '+deviceCode+'\n只输入本机刚生成的设备码。确认登录后返回应用。')}
function projectMenu(){
 let p=project(),sw=p.kind==='swift';
 list(p.name,[row('项目设置','renameProject','slider.horizontal.3'),row('导出项目 JSON','export','square.and.arrow.up'),sw&&row('导出 Swift Playground','playground','swift','在 iPad 的 Swift Playground 中运行独立副本'),sw&&row('导出 Swift 工程 ZIP','zip','archivebox'),row('删除本地项目','remove','trash')])
}
const docName=k=>'main.'+commands[k][1];
function tools(){
 const p=project(),script=isScript();
 list('构建',[
  !script&&row('云端编译 IPA','build','icloud.and.arrow.up',p.name),
  row('构建日志','console','terminal'),row('构建记录','history','clock'),
  activeJob?.id&&row('打开 GitHub 日志','logs','safari'),
  activeJob?.artifact&&row('下载未签名 IPA','download','arrow.down.circle'),
  row('服务','',''),row('GitHub','cloud','person.crop.circle',account||'未连接'),
  row('构建 AecsionX 本体','editorBuild','hammer','使用云端 Mac 编译编辑器')])
}
function settings(){
 list('设置',[row('外观','',''),...['跟随系统','浅色','深色'].map((t,i)=>row(t,'theme:'+['auto','light','dark'][i],['circle.lefthalf.filled','sun.max','moon'][i],'',db.theme===['auto','light','dark'][i])),
 row('编辑器','',''),row('代码字号','font','textformat.size',db.font+' pt'),row('显示行号','lines','list.number','',db.lines!==false),row('关于','',''),row('使用说明','help','questionmark.circle'),row('开源许可','licenses','doc.text'),row('AecsionX 2.2.0','help','info.circle','当前预览引擎 · '+(typeof axRenderer==='function'?axRenderer():'UIKit'))])
}


globalThis.ax=async v=>{
 try{
 const p=project(),[a,n]=v.action.split(':'),values=v.values||[],s=(values[0]||'').trim();
 switch(a){
 case 'assistant':return assistant({cmd:'open'});
 case 'ai':return assistant(v);
 case 'edit':return edit(v);
 case 'side':return ui('list',{title:'文件',browser:true,rows:rows()});
 case 'switch':if(db.list[+n]){db.at=+n;open(null,true)}break;
 case 'file':open(n);break;
 case 'tools':tools();break;
 case 'new':list('新建项目',Object.keys(languages).map(k=>row(languages[k],'create:'+k,k==='swift'?'swift':k==='html'?'safari':'chevron.left.forwardslash.chevron.right',commands[k]?.[4]||(k==='swift'?'本地交互预览与云端打包':'源码编辑、导出与云端打包'))));break;
 case 'event':if(model&&mode==='preview'){try{display(model.interact(v.key,v.value))}catch(e){problem(e)}}break;
 case 'demo':ask('新建 SwiftUI 项目','sample:'+n,'',[['项目名',({counter:'Counter',tasks:'Tasks',profile:'Profile'})[n]]]);break;
 case 'sample':{let q=template('swift',s);q.files['ContentView.swift']=examples[n];add(q,true);break}
 case 'create':if(n==='swift')return list('SwiftUI 模板',[row('计数器','demo:counter','plus.circle','状态、按钮、条件与动画'),row('待办列表','demo:tasks','checklist','输入、函数、数组与 ForEach'),row('个人资料','demo:profile','person.circle','绑定、滑块、步进器与导航')]);ask('新建 '+languages[n]+' 项目','make:'+n,'',[['项目名','MyApp']]);break;
 case 'make':add(template(n,s),n==='swift');break;
 case 'project':projectMenu();break;
 case 'renameProject':ask('项目设置','update','',[['项目名',p.name],...isScript()?[]:[['Bundle ID',p.bundle]]]);break;
 case 'update':{const next={...p,name:s,bundle:values[1]?.trim()??p.bundle};validate(next);db.list[db.at]=next;save();state();break}
 case 'remove':ask('移除项目？','drop','将从本机删除 '+p.name+'，请先备份。',[],true);break;
 case 'drop':db.list.splice(db.at,1);if(!db.list.length)db.list.push(template('swift','HelloSwift'));db.at=0;open(null,true);break;
 case 'add':ask('新建文件','append','',[['文件名',isScript()?'example.'+commands[p.kind][1]:webProject()?'detail.js':'Detail.swift']]);break;
 case 'append':changeFile(s);break;
 case 'rename':ask('重命名','move','',[['文件名',file]]);break;
 case 'move':if(file!=='index.html'&&file!==s)changeFile(s,p.files[file],true);break;
 case 'delete':ask('删除文件？','erase',file,[],true);break;
 case 'erase':if(file!=='index.html'&&Object.keys(p.files).length>1){delete p.files[file];open(null,null)}break;
 case 'import':return ui('import');
 case 'loaded':{
  let t=v.text,name=v.name,k=Object.keys(commands).find(k=>commands[k][1]===ext(name));
  if(ext(name)==='json')add(JSON.parse(t));
  else if(ext(name)==='html')add({...template('html',name.slice(0,-5)),files:{'index.html':t}});
  else if(k&&k!==p.kind&&!(webProject()&&k==='js'))add({...localTemplate(k,name.split('.')[0].slice(0,40)),files:{[docName(k)]:t}});
  else changeFile(name,t);break}
 case 'copy':await send('copy',{text:p.files[file]});toast('已复制');break;
 case 'export':await send('export',{text:JSON.stringify(snapshot(p))});break;
 case 'playground':case 'zip':await exportPlayground(a==='zip');break;
 case 'run':run();break;
 case 'closePanel':if(mode==='preview'){p.live=false;save()}stop();break;
 case 'stop':if(task)finishScript('已停止');else{if(mode==='preview'){p.live=false;save()}stop()}break;
 case 'stdin':ui('input',{title:'程序输入',text:p.stdin||''});break;
 case 'applyInput':p.stdin=v.text.slice(0,30000);save();run();break;
 case 'webZip':{const a={};for(let [k,t] of Object.entries(p.files))a[k]=fflate.strToU8(t);const bytes=fflate.zipSync(a);let bin='';for(let i=0;i<bytes.length;i+=8192)bin+=String.fromCharCode(...bytes.subarray(i,i+8192));await send('webZip',{base64:btoa(bin)});break}
 case 'auto':automatic=!automatic;state();if(automatic&&mode==='preview')run();toast(automatic?'自动刷新已打开':'手动刷新');break;
 case 'report':read('预览日志',messages.join('\n')||'没有输出。');break;
 case 'settings':settings();break;
 case 'lines':db.lines=typeof v.enabled==='boolean'?v.enabled:db.lines===false;save();state();break;
 case 'theme':db.theme=n;save();state();break;
 case 'font':ask('代码字号','size','输入 12 到 28 之间的整数',[['字号',String(db.font)]]);break;
 case 'size':if(!Number.isInteger(+s)||+s<12||+s>28)throw Error('字号范围为 12 到 28');db.font=+s;save();state();break;
 case 'help':read('AecsionX 2.2.0','点 ✨ 或从「…」打开 AI 编程，选择 ChatGPT 个人账号或自定义 API。发送前检查文件范围，生成后点「看差异」确认。最近一次写入可撤销。点「… → 构建 → 构建 AecsionX 本体」在云端 Mac 构建带 SwiftUI 渲染器的编辑器。\n\n点左上角打开文件栏。点项目名切换或新建项目，点 ＋ 新建文件。点右上角 ▶ 运行当前文件。SwiftUI 项目首次运行后可自动刷新，点 ▶ 重置状态。拖动分隔条调整预览大小。支持部分 SwiftUI 语法与交互。点预览日志查看不支持的项目。完整 Swift 工程请导出到 Swift Playground 运行。网页项目可导出 ZIP。\n\n脚本等待上限 10 秒，停止等待可能无法终止后台任务，支持部分语法与标准库。仅运行可信代码。点省略号可导出项目、调整字号或连接 GitHub。云端编译需要另行签名。');break;
 case 'licenses':read('开源许可',unpack(packed.notice));break;
 case 'cloud':cloud();break;
 case 'single':singleRepo();break;
 case 'useKey':await useKey();break;
 case 'device':ask('GitHub 登录','login','仅填写可信 OAuth App 的公开 Client ID。授权 repo 和 workflow 后可读写有权限的私有仓库和工作流。请勿填写密钥。',[['Client ID',db.client||'']]);break;
 case 'login':await login(s);break;
 case 'verify':if(deviceCode){await send('copy',{text:deviceCode});await openURL('/login/device');toast('已复制设备码，授权后返回应用')}break;
 case 'cancelAuth':closeModal();break;
 case 'logout':if(busy)throw Error('请等待构建结束');if(limitedRepo){await send('forgetLimited');limitedRepo=null}else await send('credential',{value:''});token=account='';jobUI(null);state();break;
 case 'register':case 'developers':case 'keys':case 'revoke':case 'newCloud':case 'newKey':
 await openURL(({register:'/settings/applications/new',developers:'/settings/developers',keys:'/settings/personal-access-tokens',revoke:'/settings/applications',newCloud:'/new?name=RunIPA-Cloud&visibility=private',newKey:'/settings/personal-access-tokens/new?name=AecsionX&expires_in=7&actions=write&contents=write&workflows=write'})[a]);break;
 case 'editorBuild':if(busy)return showConsole();if(!account)return cloud();ask('构建 AecsionX 2.2.0？','confirmEditor','将内置编辑器源码上传至 '+account+' 的'+(limitedRepo?' RunIPA-Cloud':'独立')+'私有仓库，由 GitHub Actions 的 Mac 编译 SwiftUI 渲染器。不会上传本机项目或对话。会消耗 Actions 额度，超额可能收费。');break;
 case 'confirmEditor':await buildEditor();break;
 case 'build':if(busy)return showConsole();if(!account)return cloud();validate(p);ask('上传并编译 IPA？','submit',p.name+' → '+account+'/'+repoName(p)+'\n将向私有仓库提交完整源码并配置工作流，源码会保留在历史中。请移除密钥。GitHub Actions 消耗计算额度，超额可能收费。');break;
 case 'submit':if(!account||isScript())return;await submit();break;
 case 'console':showConsole();break;
 case 'logs':if(activeJob?.id)await openURL('/'+activeJob.owner+'/'+activeJob.repo+'/actions/runs/'+activeJob.id);break;
 case 'download':if(activeJob?.artifact)await download();break;
 case 'history':if(!db.jobs.length)return toast('还没有构建记录');list('构建记录',db.jobs.map((j,i)=>row(j.name+' · '+j.state,'view:'+i,'clock',new Date(j.when).toLocaleString())));break;
 case 'view':{let j=db.jobs[+n];if(!account||j.owner!==account||limitedRepo&&j.repo!==dedicated)throw Error('请切换至对应账号或授权方式');if(busy&&activeJob!==j)throw Error('正在跟踪其他构建');activeJob=j;showConsole();log(j.name+' · '+j.state);if(!busy&&!j.done)track(j);break}
 }
 }catch(e){toast(e.message||String(e))}
};
if(typeof nativeColdStart==='string'){
 const p=project();
 file=p.last||Object.keys(p.files)[0];
 if(!Object.hasOwn(p.files,file))file=Object.keys(p.files)[0];
 mode='';playing='';state(true);
 if(nativeColdStart==='safe')toast('安全模式 · 正在使用独立草稿');
 else {setTimeout(()=>{if(!authID&&!account)restore()},1800)}
}else{open(null,true);restore()}

