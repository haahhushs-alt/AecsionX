// Dedicated JSContext, no app, network, credentials or file system bindings.
var self=globalThis,window=globalThis,console={log(){},warn(){},error(){},info(){},debug(){}};
var setTimeout=(fn,ms,...a)=>{Promise.resolve().then(()=>fn(...a));return 0},clearTimeout=()=>{};
var setImmediate=setTimeout,clearImmediate=clearTimeout;
var performance={now:()=>Date.now()};
class TextEncoder{encode(s){return Uint8Array.from(unescape(encodeURIComponent(s)),x=>x.charCodeAt(0))}}
class TextDecoder{decode(a){let b='';for(let n of new Uint8Array(a?.buffer||a||[],a?.byteOffset||0,a?.byteLength))b+=String.fromCharCode(n);try{return decodeURIComponent(escape(b))}catch{return b}}}
var __answer='',__finished=false;
function postMessage(d){__answer+=(d.text||'')+(d.error||'');if(d.done)__finished=true}

