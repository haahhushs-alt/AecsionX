const commands={
 python:['Python','py','py',`def square(n):
    return n * n

for n in range(1, 6):
    print(n, "的平方是", square(n))
`,'Python 3 语法子集 · Skulpt'],
 cpp:['C++','cpp','cpp',`#include <iostream>
using namespace std;

int main() {
    int sum = 0;
    for (int i = 1; i <= 10; ++i) {
        sum += i;
    }
    cout << "1 + ... + 10 = " << sum << endl;
    return 0;
}
`,'基础 C++ · JSCPP'],
 c:['C','c','cpp',`#include <stdio.h>

int main() {
    int x = 9;
    printf("%d * %d = %d\\n", x, x, x*x);
    return 0;
}
`,'基础 C · JSCPP 的 C 兼容语法'],
 js:['JavaScript','js','',`const numbers = [2, 4, 6, 8]
const twice = numbers.map(n => n * 2)
console.log("结果", twice)
`,'独立脚本 · 不含 DOM 或 Node.js'],
 ts:['TypeScript','ts','ts',`function greet(name: string): string {
    return "你好，" + name
}

console.log(greet("AecsionX"))
`,'本地转译 · 无类型检查'],
 sql:['SQL','sql','sql',`CREATE TABLE scores (name TEXT, score INTEGER);
INSERT INTO scores VALUES ('小林', 95), ('小陈', 87);
SELECT * FROM scores ORDER BY score DESC;
`,'SQLite · 每次在内存中新建数据库'],
 lua:['Lua','lua','lua',`local sum = 0
for i = 1, 5 do
    sum = sum + i
end
print("结果", sum)
`,'Lua 5.3 · Fengari']
};
const isScript=(p=project())=>Object.hasOwn(commands,p.kind);
const languages={html:'Web',swift:'SwiftUI',...Object.fromEntries(Object.entries(commands).map(([k,v])=>[k,v[0]]))};
const typeTitle=()=>languages[project().kind];
const localTemplate=(kind,name)=>({id:uid(),kind,name,bundle:'app.runipa.p'+uid().slice(0,10),files:{['main.'+commands[kind][1]]:commands[kind][3]}});
const swift={'ContentView.swift':`import SwiftUI

struct ContentView: View {
    @State private var count = 0

    var body: some View {
        VStack(spacing: 20) {
            Image(systemName:
                "paperplane.fill")
                .font(.system(size: 48))
                .foregroundStyle(.blue)

            Text("Hello, AecsionX!")
                .font(.largeTitle.bold())

            Button("已点击 \\(count) 次") {
                count += 1
            }
            .buttonStyle(
                .borderedProminent)
        }
        .padding()
    }
}
`,'MyApp.swift':`import SwiftUI

@main
struct MyApp: App {
    var body: some Scene {
        WindowGroup {
            ContentView()
        }
    }
}
`};
const html={'index.html':`<!doctype html>
<html lang="zh-CN">
<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width,initial-scale=1">
    <link rel="stylesheet" href="style.css">
</head>
<body>
    <main>
        <div id="orb"></div>
        <h1>午后微光</h1>
        <p>点一下，给天空换种颜色</p>
        <button>切换天空</button>
    </main>
    <script src="app.js"><\/script>
</body>
</html>`,'style.css':`body {
    margin: 0;
    display: grid;
    place-items: center;
    min-height: 100vh;
    font-family: system-ui;
    background: linear-gradient(#84bcff, #ffe7d4);
    color: #16234a;
    text-align: center;
}
#orb {
    margin: auto;
    width: 90px;
    height: 90px;
    border-radius: 50%;
    background: #fff9d9;
    box-shadow: 0 0 65px white;
}
button {
    margin-top: 14px;
    padding: 14px 28px;
    border: none;
    border-radius: 35px;
    font-size: 16px;
    background: #ffffffa1;
    color: #17274e;
}
.night {
    background: linear-gradient(#101537, #5260a6);
    color: white;
}
@media (max-height: 360px) {
    #orb { width: 52px; height: 52px; }
    h1 { font-size: 25px; margin: 12px; }
    p { margin: 8px; font-size: 14px; }
    button { margin-top: 8px; padding: 10px 22px; }
}`,'app.js':`const button = document.querySelector('button');
button.onclick = () => {
    const dark = document.body.classList.toggle('night');
    document.querySelector('h1').textContent =
        dark ? '月光漫游' : '午后微光';
};`};
const uid=()=>nativeID().replaceAll('-','').toLowerCase().slice(0,24);
function template(kind,name){if(Object.hasOwn(commands,kind))return localTemplate(kind,name);return {id:uid(),kind,name,bundle:'app.runipa.p'+uid().slice(0,10),files:{...(kind==='swift'?swift:html)}}}
let db;
{
 const text=localStorage.getItem('RunIPA1');
 if(text){
  db=JSON.parse(text);
  if(!db||!Array.isArray(db.list)||!db.list.length)throw Error('工作区无法读取，已保留原文件');
  for(const p of db.list){
   validate(p);
   if(typeof p.id!=='string'||!p.id)p.id=uid();
   if(typeof p.last!=='string'||!Object.hasOwn(p.files,p.last))p.last=Object.keys(p.files)[0];
  }
  if(!Number.isInteger(db.at)||!db.list[db.at])db.at=0;
  if(!Number.isFinite(db.font)||db.font<12||db.font>28)db.font=16;
  if(!['auto','light','dark'].includes(db.theme))db.theme='auto';
  if(!Array.isArray(db.jobs))db.jobs=[];
  if(typeof db.client!=='string')db.client='';
 }
}
swift['ContentView.swift']=examples.counter;
db??={list:[{...template('swift','Counter'),live:true}],at:0,font:16,theme:'auto',jobs:[],client:'@@CLIENT@@'};
const project=()=>db.list[db.at];
const send=(op,o={})=>bridge?bridge.postMessage({op,...o}):Promise.reject(Error('请在 AecsionX 的 iOS 客户端使用此功能'));
const wait=n=>new Promise(r=>setTimeout(r,n));
let timer,authID=0,token='',account='',busy=false,activeJob=null,pollID=0;
function validName(f,k){if(Object.hasOwn(commands,k))return /^[a-zA-Z0-9_][a-zA-Z0-9_-]{0,70}\.\w+$/.test(f)&&f.split('.').pop()===commands[k][1];return /^[a-zA-Z0-9_][a-zA-Z0-9_-]{0,70}\.(swift|html|css|js)$/.test(f)&&(k==='swift')===f.endsWith('.swift')}
function validate(p){
 if(!Object.hasOwn(languages,p.kind)||!p.name.trim()||p.name.length>40||!/^[a-zA-Z][a-zA-Z0-9-]*(\.[a-zA-Z0-9-]+){2,}$/.test(p.bundle)||p.bundle.length>128)throw Error('请填写名称和有效的标识符，如 com.demo.myapp');
 let names=Object.keys(p.files);
 if(names.length<1||names.length>80||new Set(names.map(n=>n.toLowerCase())).size!==names.length||names.some(n=>!validName(n,p.kind)||typeof p.files[n]!=='string')||(p.kind==='html'&&!names.includes('index.html')))throw Error('请检查文件名、类型和入口。项目最多可含 80 个文件。')
}
function snapshot(p){return {name:p.name,bundle:p.bundle,kind:p.kind,files:p.files}}
function playgroundFiles(p){
 validate(p);
 if(p.kind!=='swift'||Object.keys(p.files).some(f=>f.toLowerCase()==='package.swift'))throw Error('请保留 Package.swift 文件名供导出工具使用');
 const title=p.name.replace(/[^\p{L}\p{N} _-]/gu,'').trim()||'AecsionXApp';
 const spec=`// swift-tools-version: 5.9
import PackageDescription
import AppleProductTypes

let package = Package(
    name: "${title}",
    platforms: [.iOS("16.0")],
    products: [
        .iOSApplication(
            name: "${title}",
            targets: ["AppModule"],
            bundleIdentifier: "${p.bundle}",
            displayVersion: "1.0",
            bundleVersion: "1",
            appIcon: .placeholder(icon: .pencil),
            accentColor: .presetColor(.blue),
            supportedDeviceFamilies: [.pad, .phone],
            supportedInterfaceOrientations: [.portrait, .landscapeLeft, .landscapeRight, .portraitUpsideDown(.when(deviceFamilies: [.pad]))]
        )
    ],
    targets: [.executableTarget(name: "AppModule", path: ".")]
)
`;
 return {...p.files,'Package.swift':spec}
}
async function exportPlayground(zip){
 const files=playgroundFiles(project());
 if(!zip){await send('playground',{files});closeModal();return}
 let items={};
 for(let [k,v] of Object.entries(files))items['AecsionXApp.swiftpm/'+k]=fflate.strToU8(v);
 const data=fflate.zipSync(items);
 {
   let binary='';for(let i=0;i<data.length;i+=8192)binary+=String.fromCharCode(...data.subarray(i,i+8192));
   await send('zipPlayground',{base64:btoa(binary)})
 }
 closeModal()
}
