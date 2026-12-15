// Executed only in the disposable worker owned by the sandboxed runner.
self.onmessage=async function({data}){
 const {kind,source,input}=data;
 let output='',pos=0,lines=input.split(/\r?\n/),used=0;
 function emit(value){
  used+=String(value).length;if(used>80000)throw Error('输出已达 80,000 字符上限');
  output+=String(value);
  if(output.length>=2048){postMessage({text:output});output=''}
 }
 const stringify=v=>{try{return typeof v==='string'?v:JSON.stringify(v)??String(v)}catch{return String(v)}};
 const write=(...args)=>emit(args.map(stringify).join(' ')+'\n');
 const readLine=()=>lines[pos++]??'';
 const finish=error=>postMessage({text:output,done:true,error:error?String(error).slice(0,1800):''});
 try{
  for(const k of ['log','info','error','warn','debug'])console[k]=write;
  if(kind==='python'){
   Sk.configure({output:emit,read:f=>{
    const file=Sk.builtinFiles?.files?.[f];if(file==null)throw '无法加载 '+f;return file
   },inputfun:p=>{if(p)emit(p);return Promise.resolve(readLine())},inputfunTakesPrompt:true,
   __future__:Sk.python3,execLimit:6500,yieldLimit:100});
   await Sk.misceval.asyncToPromise(()=>Sk.importMainWithBody('<main>',false,source,true));
  }else if(kind==='c'||kind==='cpp'){
   const result=JSCPP.run(source,input,{stdio:{write:emit}});
   if(result)emit('\n退出码 '+result);
  }else if(kind==='lua'){
   const {lua,lauxlib,lualib,to_luastring:enc,to_jsstring:dec}=fengari;
   const L=lauxlib.luaL_newstate();lualib.luaL_openlibs(L);
   const expose=(name,fn)=>{lua.lua_pushjsfunction(L,fn);lua.lua_setglobal(L,enc(name))};
   expose('_input',state=>{if(pos>=lines.length)lua.lua_pushnil(state);else lua.lua_pushstring(state,enc(readLine()));return 1});
   expose('_out',state=>{emit(dec(lua.lua_tostring(state,1)));return 0});
   let init='io={write=function(...) for i=1,select("#",...) do _out(tostring(select(i,...))) end end,read=function(mode) local s=_input(); if mode=="*n" or mode=="n" then return tonumber(s) end; return s end}; print=function(...) for i=1,select("#",...) do if i>1 then _out("\\t") end; _out(tostring(select(i,...))) end; _out("\\n") end';
   for(const chunk of [init,source])if(lauxlib.luaL_dostring(L,enc(chunk))!==lua.LUA_OK)throw Error(dec(lua.lua_tostring(L,-1)));
   lua.lua_close(L)
  }else if(kind==='sql'){
   const SQL=await initSqlJs({});const db=new SQL.Database();
   try{const result=db.exec(source);for(const t of result){
     emit(t.columns.join('  │  ')+'\n');
     for(const row of t.values)emit(row.map(x=>x===null?'NULL':String(x)).join('  │  ')+'\n')
   }if(!result.length)write('已执行，影响 '+db.getRowsModified()+' 行')}finally{db.close()}
  }else if(kind==='js'||kind==='ts'){
   let body=source;
   if(kind==='ts'||kind==='js'){
    const limiter=context=>{
      const f=context.factory;
      function visit(n){
       n=ts.visitEachChild(n,visit,context);
       if(ts.isIterationStatement(n,false)){
        const check=f.createExpressionStatement(f.createCallExpression(f.createIdentifier('__axTick'),undefined,[]));
        return f.restoreOuterExpressions(n,ts.visitEachChild(n,c=>c===n.statement?f.createBlock([check,c],true):c,context),0)
       }return n
      }
      return root=>ts.visitNode(root,visit)
    };
    const result=ts.transpileModule(source,{transformers:{before:[limiter]},reportDiagnostics:true,compilerOptions:{target:ts.ScriptTarget.ES2020,module:ts.ModuleKind.None}});
    const err=result.diagnostics?.find(d=>d.category===ts.DiagnosticCategory.Error);
    if(err)throw Error(ts.flattenDiagnosticMessageText(err.messageText,'\n'));
    body=result.outputText
   }
   const AsyncFunction=Object.getPrototypeOf(async function(){}).constructor;
   await new AsyncFunction('readLine','print','prompt','input','__axTick','"use strict";\n'+body)(readLine,write,readLine,input,(()=>{let count=0;return ()=>{if(++count>2000000)throw Error("已达到循环次数上限")}})())
  }else throw Error('未知语言');
  finish()
 }catch(e){finish(e?.toString?.()||'运行失败')}
};
