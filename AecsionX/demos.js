const examples={
 counter:`import SwiftUI

struct ContentView: View {
    @State private var count = 0
    @State private var starred = false

    var body: some View {
        VStack(spacing: 18) {
            Image(systemName: starred ? "star.fill" : "sparkles")
                .font(.system(size: 44))
                .foregroundStyle(starred ? .orange : .indigo)
            Text("AecsionX")
                .font(.title.bold())
            Text("\\(count)")
                .font(.system(size: 46))
                .bold()
            HStack(spacing: 12) {
                Button("− 1") { count -= 1 }
                    .buttonStyle(.bordered)
                Button("+ 1") {
                    withAnimation { count += 1 }
                }
                .buttonStyle(.borderedProminent)
                Button("归零") { count = 0 }
            }
            Toggle("标记星号", isOn: $starred)
            if starred {
                Text("今天已完成 \\(count) 次")
                    .foregroundStyle(.secondary)
            }
        }
        .padding()
    }
}`,
 tasks:`import SwiftUI

struct ContentView: View {
    @State private var draft = ""
    @State private var items = ["读一本书", "写几行代码"]

    func add() {
        if !draft.isEmpty {
            items.append(draft)
            draft = ""
        }
    }

    var body: some View {
        VStack(spacing: 14) {
            Text("待办 · \\(items.count)")
                .font(.title.bold())
            TextField("输入新任务", text: $draft)
                .textFieldStyle(.roundedBorder)
            Button("添加任务") { add() }
                .buttonStyle(.borderedProminent)
                .disabled(draft.isEmpty)
            Divider()
            ForEach(items.indices, id: \\.self) { i in
                HStack {
                    Text(items[i])
                    Spacer()
                    Button("完成") { items.remove(at: i) }
                }
            }
            if items.isEmpty {
                Text("全部完成！").foregroundColor(.green)
            }
        }.padding()
    }
}`,
 profile:`import SwiftUI

struct ContentView: View {
    @State private var name = "Alex"
    @State private var level = 3
    @State private var progress = 0.65

    var body: some View {
        NavigationStack {
            VStack(spacing: 16) {
                Text("你好，\\(name)").font(.title)
                TextField("你的名字", text: $name)
                    .textFieldStyle(.roundedBorder)
                Stepper("等级 \\(level)", value: $level, in: 1...10)
                Slider(value: $progress, in: 0...1)
                ProgressView(value: progress)
                Text("进度 \\(Int(progress * 100))%")
                NavigationLink("查看详情") {
                    Text("\\(name) · Lv.\\(level)").font(.title2)
                }
            }.padding()
        }
    }
}`
};
