// Run after loading Engine.js with the mock native bindings in tests/run.py.
function exercise(){
 let count=0;
 function assert(cond,label){if(!cond)throw Error('failed '+label);count++}
 let m,s;
 function load(x,carry){m=swiftMachine(typeof x==='object'?x:{'ContentView.swift':x},carry);s=m.refresh()}
 function all(t=s.tree){return [t,...(t.children||[]).flatMap(all)]}
 function get(k){const n=all().find(x=>x.type===k||x.text===k);assert(n,'missing '+k+' in '+all().map(x=>x.text).join('|'));return n}
 function tap(k,val){let n=get(k);s=m.interact(n.tap||n.change,val);assert(!!s,'event '+k)}
 load(examples.counter);get('0');tap('+ 1');get('1');tap('+ 1');get('2');tap('Toggle',true);get('今天已完成 2 次');
 load(examples.counter.replace('AecsionX','Live'),m);get('2');get('Live');
 tap('归零');get('0');
 load(examples.tasks);get('待办 · 2');tap('TextField','打球');tap('添加任务');get('打球');get('待办 · 3');tap('完成');get('待办 · 2');
 load(examples.profile);tap('TextField','李明');get('你好，李明');tap('Slider',0.73);get('进度 73%');tap('Stepper',7);get('等级 7');tap('查看详情');get('李明 · Lv.7');tap('‹ 返回');get('等级 7');
 load(`import SwiftUI
 struct ContentView: View {
 @State private var count = 0
 var body: some View {
 VStack {
 Text("点击了 \\(count) 次")
 Button("点击我") {
 count += 1
 }
 }
 }
 }`);tap('点击我');get('点击了 1 次');
 load({'Main.swift':`struct ContentView: View {
 @State var n = 2
 var double: Int { n * 2 }
 func bump(_ delta: Int) { n += delta }
 var body: some View {
 Child(value:$n)
 Button(action: { bump(2) }) { Text("Add") }
 Text("value: \\(double)")
 ForEach(1...3, id: \\.self) { i in Text("Row \\(i)") }
 if n > 3 { Text("big") } else { Text("small") }
 }
 }`,'Child.swift':`struct Child: View {
 @Binding var value: Int
 var body: some View { Button("child") { value += 1 } }
 }`});
 get('value: 4');get('small');tap('child');get('value: 6');tap('Button');get('Row 3');let n=all().find(x=>x.children?.[0]?.text==='Add');s=m.interact(n.tap);get('big');get('value: 12');
 let failed=false;try{load('VStack { Text("x")')}catch{failed=true}assert(failed,'malformed source');
 load('VStack { Text("Okay") }');get('Okay');
 load(`struct ContentView: View {
 @State var tab = 0
 @State var showing = false
 var body: some View {
 VStack {
 Picker("选择", selection: $tab) {
 Text("A").tag(0)
 Text("B").tag(1)
 }.pickerStyle(.segmented)
 switch tab {
 case 0: Text("first")
 default: Text("second")
 }
 Button("弹出") { showing.toggle() }
 }.sheet(isPresented: $showing) {
 Text("详情面板")
 Button("完成") { showing = false }
 }
 }
 }`);get('first');tap('Picker',1);get('second');tap('弹出');get('详情面板');tap('完成');get('second');
 load(`struct ContentView: View {
 @State var value = 0
 var body: some View {
 Text("数字 \\(value)").onTapGesture { value += 1 }
 Button("sum") { for i in 1...3 { value += i } }
 }
 }`);tap('数字 0');tap('sum');get('数字 7');
 load('VStack { ForEach(0..<4) { i in Text("item \\(i)") } }');get('item 3');
 return count
}
exercise()
