const runner='@@WORKFLOW@@', base='https://github.com', openURL=path=>send('open',{path:base+path});
function to64(s){let a=fflate.strToU8(s),b='';for(let i=0;i<a.length;i+=8192)b+=String.fromCharCode(...a.slice(i,i+8192));return btoa(b)}
let limitedRepo=null;
const dedicated='RunIPA-Cloud';
const authErrors={
 device_flow_disabled:'请打开下方 OAuth Apps 设置，选择你登记的应用，勾选 Enable Device Flow 并保存。',
 incorrect_client_credentials:'GitHub 没有识别这个应用编号。请从 OAuth Apps 的对应应用页面重新复制 Client ID，保留大小写。',
 invalid_client:'请检查使用的是 AecsionX 的 OAuth App Client ID，并确认应用仍然存在。',
 incorrect_device_code:'设备码无效，请重新登录并使用新验证码。',
 expired_token:'设备码已过期，请重新登录。',
 access_denied:'你已取消授权。需要连接时可重新登录。',
 unsupported_grant_type:'GitHub 无法识别授权方式，请检查网络连接及版本。'
};
function loginProblem(path,status,err,response={}){
 let step=path==='/login/device/code'?'获取设备码':path==='/user'?'读取账号':'确认授权';
 let reason=Object.hasOwn(authErrors,err)?authErrors[err]:'';
 if(!reason&&status===404)reason=step==='获取设备码'
   ?'设备登录接口未返回验证码。可以直接选下方「连接专用仓库」，无需设备码。'
   :step==='读取账号'?'授权后无法访问 api.github.com/user，请检查网络后重新登录。':'未能确认设备授权，请核对 GitHub 应用设置，并使用新验证码重试。';
 if(!reason)reason=status===429?'请求过于频繁，请稍后再试。':status===401?'授权已失效，请重新登录。':status===403?'GitHub 拒绝了请求，请检查账号授权和请求频率。':'请检查网络连接和 GitHub 应用设置后重试。';
 if(status===404&&response.gh){
   const kind={'text/html':'网页','application/json':'JSON','text/plain':'文本'}[response.mime]||'其他';
   reason+='（诊断：'+(response.gh==='yes'?'有 GitHub 请求标识':'无 GitHub 请求标识')+' · '+kind+'）'
 }
 const detail=[status>=300?'HTTP '+status:'',Object.hasOwn(authErrors,err)?err:''].filter(Boolean).join(' · ');
 return Object.assign(Error(step+'失败'+(detail?'（'+detail+'）':'')+'。'+reason),{status})
}
async function api(path,method='GET',data,download=false){
 const oauth=path.startsWith('/login/'),auth=oauth||path==='/user';
 const args={path,method};
 if(path==='/login/device/code'){
   args.publicQuery=new URLSearchParams({client_id:data.client_id}).toString();
   args.form=new URLSearchParams({scope:data.scope}).toString();
 }else if(oauth)args.form=new URLSearchParams(data).toString();
 else{
  if(!token)throw Error('请先登录 GitHub');
  if(limitedRepo){
   const root='/repos/'+limitedRepo.owner+'/'+dedicated;
   if(path!=='/user'&&!(limitedRepo.owner&&(path===root||path.startsWith(root+'/'))))throw Error('此会话只能访问专用仓库。');
   args.limited=true
  }else args.token=token;
  if(data)args.data=data;if(download)args.download=true
 }
 let r;
 try{r=await send('api',args)}catch(e){if(auth)throw loginProblem(path,0);throw e}
 let j={};
 try{j=JSON.parse(r.body||'{}')}catch{
  if(oauth&&/^(?:device_code|user_code|access_token|error)=/.test(r.body))j=Object.fromEntries(new URLSearchParams(r.body));
  else if(r.status<300)throw auth?loginProblem(path,r.status):Error('GitHub 返回了无法读取的内容')
 }
 if(!j||typeof j!=='object')j={};
 if(oauth&&path.endsWith('/access_token')&&[200,400].includes(r.status)&&['authorization_pending','slow_down'].includes(j.error))return j;
 if(auth&&(r.status>=300||r.status<200||j.error))throw loginProblem(path,r.status,j.error,r);
 if(path==='/user'&&!j.login)throw loginProblem(path,r.status);
 if(r.status>=300||r.status<200){
  if(r.status===403&&path.endsWith('/dispatches')&&j.message?.includes('personal access token'))throw Object.assign(Error('令牌不能启动构建。请检查该仓库的 Actions 写入权限。'),{status:403});
  if(r.status===422&&j.message?.includes('Actions has been disabled'))throw Object.assign(Error('GitHub 已停用 Actions，请联系 GitHub 支持审核。'),{status:422,disabled:true});
  const msg={401:'登录已失效，请重新登录',403:'请检查仓库权限、Actions 设置或 GitHub 请求额度',404:'仓库或工作流尚未就绪',422:'请检查仓库名、分支或工作流参数'}[r.status]||'请求失败';
  throw Object.assign(Error(msg+'（'+r.status+'） '+(j.message||j.error_description||'')),{status:r.status})
 }
 return j
}
async function useKey(){
 const start=authID;
 try{
  const answer=await send('limited');
  if(answer!=='ok')return;
  if(start!==authID){await send('forgetLimited');return}
  toast('正在核对账号和私有仓库…');
  const marker=authID;
  limitedRepo={owner:''};token='native-only';
  try{
   const user=await api('/user');
   if(marker!==authID)throw Error('已取消');
   if(!/^[a-z0-9-]+$/i.test(user.login))throw Error('请选择个人账号');
   limitedRepo.owner=user.login;
   const r=await api('/repos/'+user.login+'/'+dedicated);
   if(marker!==authID)throw Error('已取消');
   if(!r.private||r.name!==dedicated||r.owner?.login!==user.login||!r.id||r.fork||r.archived)throw Error('请使用自己名下的 RunIPA-Cloud 私有仓库，不能使用公开、派生或已归档的仓库。');
   if(r.permissions?.push===false)throw Error('仓库无法写入，请检查授权。');
   limitedRepo.id=r.id;account=user.login;accountUI();closeModal();jobUI(null);
   log('已连接 '+account+'/'+dedicated,'green');toast('专用仓库已连接。现在可以点「编译」。');
   const recent=db.jobs.find(x=>x.owner===account&&x.repo===dedicated&&!x.done);
   if(recent)track(recent)
  }catch(e){
   limitedRepo=null;token='';await send('forgetLimited');
   if(marker!==authID)return;
   singleRepo(e.status===404?'找不到 RunIPA-Cloud，请确认名称和令牌所选仓库。':e.status===401?'令牌无效或已过期，请在 GitHub 重新生成。':e.message||'无法连接，请稍后重试。')
  }
 }catch(e){if(start===authID)singleRepo(e.message||'连接失败，请重试。')}
}
async function login(client){
 let client_id=client.replace(/[\s\u200B-\u200D\uFEFF]/g,'');if(!/^[A-Za-z0-9_]{12,30}$/.test(client_id))throw Error('请粘贴 GitHub 页面上的公开 Client ID');
 db.client=client_id;save();
 toast('正在请求设备码…');let id=++authID;
 try{
  let r=await api('/login/device/code','POST',{client_id,scope:'repo workflow'});
  if(id!==authID)return;if(!r.user_code||!r.device_code)throw loginProblem('/login/device/code',200);
  deviceCode=r.user_code; verification();id=authID;
  let ms=1000*Math.max(5,Number(r.interval)||5),until=Date.now()+1000*(Number(r.expires_in)||900);
  while(Date.now()<until){await wait(ms);if(id!==authID)return;
   let j=await api('/login/oauth/access_token','POST',{client_id,device_code:r.device_code,grant_type:'urn:ietf:params:oauth:grant-type:device_code'});
   if(id!==authID)return;
   if(j.error==='authorization_pending')continue;
   if(j.error==='slow_down'){ms+=5000;continue}
   if(!j.access_token)throw loginProblem('/login/oauth/access_token',200);
   token=j.access_token;let user=await api('/user');if(id!==authID){token='';return}
   account=user.login;accountUI();closeModal();log('已连接 GitHub · '+account,'green');
   try{await send('credential',{value:token})}catch(e){toast(e.message)}
   return
  }throw Error('验证码已过期，请重试')
 }catch(e){if(id!==authID)return;token='';cloud(e.message||'连接失败，请检查网络后重试。')}
}
async function restore(){
 if(!bridge)return;
 const id=authID;
 try{let t=await send('credential');if(!t||id!==authID)return;token=t;
 let user=await api('/user');if(id!==authID){token='';return}account=user.login;accountUI();
 let job=db.jobs.find(x=>x.owner===account&&!x.done);if(job)track(job)
 }catch{token='';log('暂时无法恢复登录，可在账号页面重新连接。')}
}
const repoName=p=>limitedRepo?dedicated:'RunIPA-'+p.id.slice(0,12);
async function submit(){
 if(busy)return;
 let p=project();validate(p);
 const data=JSON.stringify(snapshot(p));if(fflate.strToU8(data).length>900000)throw Error('单次上传最多 900 KB，请缩小项目');
 closeModal();showConsole();busy=true;buildLog='';jobUI(null);
 const job=uid(),repo=repoName(p),owner=account,root='/repos/'+owner+'/'+repo;
 let step=t=>{showState(t);log(t)};
 try{
  let remote;
  if(limitedRepo){
   step('正在检查专用私有仓库');remote=await api(root);
   if(remote.archived||remote.fork)throw Error('专用仓库不可用')
  }else if(!p.remote||p.remote.owner!==owner){
   step('创建私有仓库 '+repo);
   remote=await api('/user/repos','POST',{name:repo,private:true,auto_init:true,description:'AecsionX · iOS builds'});
   if(!remote.private||remote.owner.login!==owner)throw Error('仓库不符合私有设置，已停止上传');
   p.remote={owner,id:remote.id};save()
  }else{
   step('正在检查私有仓库');remote=await api(root)
  }
  if(!remote.private||remote.id!==(limitedRepo||p.remote).id||remote.owner.login!==owner||remote.name!==repo)throw Error('仓库身份或可见性已变更，已停止上传');
  let ref=remote.default_branch;
  const workflow=root+'/contents/.github/workflows/runipa.yml';
  step('检查 macOS 构建配置');
  let spec;
  try{spec=await api(workflow)}catch(e){if(e.status!==404)throw e}
  if(!spec){
   await api(workflow,'PUT',{branch:ref,message:'Configure AecsionX build',content:runner});
  }else if(spec.content.replace(/\s/g,'')!==runner)throw Error('远端工作流与内置版本不同，已停止上传。请先核对仓库中的 runipa.yml。');
  step('上传源码快照');
  await api(root+'/contents/Builds/'+job+'.json','PUT',{branch:ref,message:'Build '+job,content:to64(data)});
  step('正在请求云端 Mac');
  let result;
  for(let n=0;n<5;n++){
   try{result=await api(root+'/actions/workflows/runipa.yml/dispatches','POST',{ref,inputs:{job}});break}
   catch(e){if(e.disabled||n===4||![404,422].includes(e.status))throw e;await wait(2500)}
  }
  let j={owner,repo,job,id:result.workflow_run_id||null,name:p.name,when:Date.now(),state:'已提交',done:false};
  db.jobs.unshift(j);db.jobs=db.jobs.slice(0,30);save();log('已提交。离开 AecsionX 后，云端仍可继续构建。','green');track(j)
 }catch(e){busy=false;showState('提交失败','red');log(limitedRepo&&[403,404].includes(e.status)?'请检查 RunIPA-Cloud 已添加 README，并确认令牌仅授权这个仓库的 Actions、Contents、Workflows 读写权限。'+e.message:e.message,'red');toast('提交失败，请查看构建控制台')}
}
function endpoint(j){return '/repos/'+j.owner+'/'+j.repo+'/actions/runs'}
async function track(j){
 const my=++pollID;busy=true;jobUI(j);let errors=0;
 const url=endpoint(j);
 while(my===pollID){
  try{
   if(!j.id){
    const list=await api(url.replace(/runs$/,'workflows/'+(j.editor?(j.name?.includes('2.1.1')?'aecsionx-211':'aecsionx-220'):'runipa')+'.yml/runs?event=workflow_dispatch&per_page=30'));
    j.id=list.workflow_runs.find(x=>x.display_title===(j.editor?'AecsionX · ':'RunIPA · ')+j.job)?.id;
    if(!j.id){if(Date.now()-j.when>120000)throw Error('暂未找到任务，请在 GitHub Actions 页面查看');await wait(4000);continue}
   }
   let r=await api(url+'/'+j.id);if(my!==pollID)return;
   let state=r.status==='completed'?({success:'成功',cancelled:'已取消',failure:'失败',timed_out:'已超时'}[r.conclusion]||r.conclusion):r.status==='in_progress'?'编译中':'排队中';
   if(j.state!==state)log('构建 #'+r.run_number+' · '+state);
   j.state=state;jobUI(j);save();
   if(r.status==='completed'){
    if(r.conclusion==='success'){
     let list=await api(url+'/'+j.id+'/artifacts');const a=list.artifacts.find(x=>!x.expired&&(j.editor?x.name==='AecsionX-SwiftUI':x.name.startsWith('RunIPA-')));
     if(!a)throw Error('没有可用的构建文件，请查看 GitHub 日志');
     j.artifact=a.id;log('构建成功。点「下载 IPA」保存 ZIP，解压后得到未签名 IPA。','green')
    }else{
     log('构建未成功。点「日志」查看 GitHub 上的具体报错。','red');
     try{const jobs=await api(url+'/'+j.id+'/jobs');for(let v of jobs.jobs)for(let s of v.steps||[])if(s.conclusion==='failure')log('失败步骤 · '+s.name,'red')}catch{}
    }
    j.done=true;save();jobUI(j);busy=false;return
   }
   errors=0
  }catch(e){if(my!==pollID)return;if(++errors>=3||[401,403].includes(e.status)){busy=false;log(e.message+'。可从构建记录重新查询。','red');showState('查询暂停');return}}
  await wait(5500)
 }
}
async function download(){
 const j=activeJob;if(j.owner!==account)return cloud();
 log('正在下载 ZIP…');
 try{await api(`/repos/${j.owner}/${j.repo}/actions/artifacts/${j.artifact}/zip`,'GET',null,true);log('请在系统文件选择器中选择保存位置。')}
 catch(e){log(e.message+'。可点「日志」从 GitHub 下载，或重新编译。','red')}
}

function editorRepo(){return limitedRepo?dedicated:'AecsionX-Editor-'+db.aiBuildID}
async function buildEditor(){
 if(busy||!account)return;
 if(!db.aiBuildID){db.aiBuildID=uid().slice(0,12);if(!save())return}
 const repo=editorRepo(),owner=account,job=uid(),root='/repos/'+owner+'/'+repo;
 const flow='aecsionx-220.yml',workflow=root+'/contents/.github/workflows/'+flow;
 const digest='@@EDITOR_SHA@@',spec='@@EDITOR_FLOW@@';
 showConsole();busy=true;buildLog='';jobUI(null);
 try{
  log('检查编辑器构建仓库 '+repo);
  let remote;
  if(!limitedRepo&&db.editorRepo?.owner!==owner){
   remote=await api('/user/repos','POST',{name:repo,private:true,auto_init:true,description:'AecsionX · SwiftUI renderer'});
   db.editorRepo={owner,id:remote.id};if(!save())throw Error('无法保存仓库标识')
  }else remote=await api(root);
  if(!remote.private||remote.archived||remote.fork||remote.id!==(limitedRepo||db.editorRepo).id||remote.owner.login!==owner||remote.name!==repo)throw Error('请检查私有仓库及所有者');
  const ref=remote.default_branch;let old;
  try{old=await api(workflow)}catch(e){if(e.status!==404)throw e}
  if(!old)await api(workflow,'PUT',{branch:ref,message:'Install editor build workflow',content:spec});
  else if(old.content.replace(/\s/g,'')!==spec)throw Error('工作流内容已改变，已停止上传');
  log('提交 AecsionX 2.2.0 编辑器源码，不包含本机项目');
  await api(root+'/contents/Editor/'+job+'.zip','PUT',{branch:ref,message:'Editor '+job,content:resourceData('editor')});
  log('请求 macOS · Xcode / SwiftUI');
  let r;
  for(let i=0;i<5;i++){
   try{r=await api(root+'/actions/workflows/'+flow+'/dispatches','POST',{ref,inputs:{job,digest}});break}
   catch(e){if(e.disabled||i===4||![404,422].includes(e.status))throw e;await wait(2500)}
  }
  let j={owner,repo,job,editor:true,id:r.workflow_run_id||null,name:'AecsionX 2.2.0 · SwiftUI',when:Date.now(),state:'已提交',done:false};
  db.jobs.unshift(j);db.jobs=db.jobs.slice(0,30);save();log('已提交，可在构建记录中查看进度。');track(j)
 }catch(e){busy=false;log('提交失败 · '+e.message);showState('提交失败')}
}

