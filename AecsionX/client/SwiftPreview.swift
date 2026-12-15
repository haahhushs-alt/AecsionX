import UIKit
import SwiftUI

// The parser supplies a bounded tree and event IDs. Only this precompiled set of
// controls is constructed. No dynamic compilation or loading of user code.
private typealias Record = [String: Any]

private final class LiveStore: ObservableObject {
    @Published var tree: Record = [:]
    var send: (String, Any) -> Void = { _, _ in }
}

@objc(AXSwiftHost)
final class AXSwiftHost: UIViewController {
    private let store = LiveStore()
    private var host: UIViewController?

    override func viewDidLoad() {
        super.viewDidLoad()
        let controller = UIHostingController(rootView: LiveBody(store: store))
        addChild(controller)
        controller.view.frame = view.bounds
        controller.view.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        view.addSubview(controller.view)
        controller.didMove(toParent: self)
        host = controller
    }

    @objc(applyTree:animated:callback:)
    func applyTree(_ data: NSDictionary, animated: Bool, callback: @escaping (NSString, Any) -> Void) {
        guard let root = data as? Record else { return }
        store.send = { key, value in callback(key as NSString, value) }
        if animated {
            withAnimation(.easeInOut(duration: 0.22)) { store.tree = root }
        } else {
            store.tree = root
        }
    }
}

private struct LiveBody: View {
    @ObservedObject var store: LiveStore
    var body: some View {
        ScrollView {
            Node(data: store.tree, send: store.send)
                .frame(maxWidth: .infinity)
                .padding(14)
        }
        .scrollDismissesKeyboard(.interactively)
    }
}

private struct Node: View {
    let data: Record
    let send: (String, Any) -> Void

    private func number(_ name: String, _ fallback: CGFloat, _ lo: CGFloat = 0, _ hi: CGFloat = 1600) -> CGFloat {
        guard let n = data[name] as? NSNumber, n.doubleValue.isFinite else { return fallback }
        return min(max(CGFloat(n.doubleValue), lo), hi)
    }
    private func string(_ name: String) -> String { data[name] as? String ?? "" }
    private var kind: String { string("type") }
    private var text: String { string("text") }
    private var children: [Record] { data["children"] as? [Record] ?? [] }
    private var color: Color? { palette[string("color")] }
    private var palette: [String:Color] {
        ["red": .red, "blue": .blue, "green": .green, "orange": .orange, "indigo": .indigo,
         "purple": .purple, "pink": .pink, "gray": .gray, "yellow": .yellow, "teal": .teal,
         "mint": .mint, "cyan": .cyan, "white": .white, "black": .black, "primary": .primary,
         "secondary": .secondary, "clear": .clear, "brown": .brown]
    }

    private func binding<T>(_ fallback: T) -> Binding<T> {
        Binding(get: { data["value"] as? T ?? fallback }, set: { send(string("change"), $0) })
    }

    private func nested() -> AnyView {
        let nodes = children
        return AnyView(ForEach(nodes.indices, id: \.self) { i in
            Node(data: nodes[i], send: send)
        })
    }

    private func content() -> AnyView {
        let gap = number("spacing", 10, 0, 100)
        let minValue = Double(number("min", 0, -10000000, 10000000))
        let maxValue = max(minValue + 0.0001,Double(number("max", 1, -10000000, 10000000)))
        let step = Double(number("step", 0, 0, 100000))
        let alignment: HorizontalAlignment = string("align") == "leading" ? .leading : string("align") == "trailing" ? .trailing : .center
        switch kind {
        case "Text": return AnyView(Text(verbatim: text))
        case "Label": return AnyView(Label(text, systemImage: string("icon")))
        case "Image": return AnyView(Image(systemName: string("icon")))
        case "Button", "NavigationLink":
            let button = Button(action: { send(string("tap"), "") }) {
                if children.isEmpty { Text(verbatim: text) } else { nested() }
            }
            switch string("style") {
            case "borderedProminent": return AnyView(button.buttonStyle(.borderedProminent))
            case "bordered": return AnyView(button.buttonStyle(.bordered))
            case "plain": return AnyView(button.buttonStyle(.plain))
            default: return AnyView(button)
            }
        case "TextField": return AnyView(TextField(text, text: binding("")).textFieldStyle(.roundedBorder))
        case "TextEditor": return AnyView(TextEditor(text: binding("")).frame(minHeight: 90))
        case "SecureField": return AnyView(SecureField(text, text: binding("")).textFieldStyle(.roundedBorder))
        case "Toggle": return AnyView(Toggle(text, isOn: binding(false)))
        case "Picker":
            let options = data["choices"] as? [String] ?? []
            return AnyView(Picker(text, selection: binding(0)) {
                ForEach(options.indices,id: \.self) { i in Text(options[i]).tag(i) }
            }.pickerStyle(.segmented))
        case "Slider":
            if step > 0 { return AnyView(Slider(value: binding(minValue), in: minValue...maxValue, step: step)) }
            return AnyView(Slider(value: binding(minValue), in: minValue...maxValue))
        case "Stepper": return AnyView(Stepper(text, value: binding(minValue), in: minValue...maxValue, step: step > 0 ? step : 1))
        case "ProgressView":
            let progress = (data["value"] as? NSNumber)?.doubleValue ?? -1
            if progress < 0 { return AnyView(ProgressView()) }
            return AnyView(ProgressView(value: min(1, progress)))
        case "Divider": return AnyView(Divider())
        case "Spacer": return AnyView(Spacer(minLength: 12))
        case "Circle": return AnyView(Circle().fill(palette[string("bg")] ?? color ?? .blue))
        case "Capsule": return AnyView(Capsule().fill(palette[string("bg")] ?? color ?? .blue))
        case "Rectangle", "RoundedRectangle":
            return AnyView(RoundedRectangle(cornerRadius: number("radius",0)).fill(palette[string("bg")] ?? color ?? .blue))
        case "HStack","LazyHStack": return AnyView(HStack(spacing: gap) { nested() })
        case "ZStack": return AnyView(ZStack { nested() })
        case "Group": return nested()
        default:
            return AnyView(VStack(alignment: alignment, spacing: gap) {
                if kind == "Section" && !text.isEmpty { Text(text).font(.headline) }
                if !string("heading").isEmpty { Text(string("heading")).font(.title.bold()) }
                nested()
            })
        }
    }

    var body: some View {
        let shape = ["Circle","Rectangle","RoundedRectangle","Capsule"].contains(kind)
        let width = number("w", 0), height = number("h", shape ? 68 : 0)
        var result = content()
        if data["size"] != nil || data["bold"] != nil || data["italic"] != nil {
            var font = Font.system(size: number("size",17,6,90), weight: data["bold"] as? Bool == true ? .bold : .regular)
            if data["italic"] as? Bool == true { font = font.italic() }
            result = AnyView(result.font(font))
        }
        if let tint = color { result = AnyView(result.foregroundColor(tint).tint(tint)) }
        if !string("tap").isEmpty && kind != "Button" && kind != "NavigationLink" {
            result = AnyView(result.onTapGesture { send(string("tap"),"") })
        }
        return result.frame(width: width > 0 ? width : nil, height: height > 0 ? height : nil)
            .frame(maxWidth: data["fillWidth"] as? Bool == true ? .infinity : nil)
            .padding(number("pad", 0, 0, 70))
            .background(shape ? Color.clear : palette[string("bg")] ?? Color.clear)
            .cornerRadius(number("radius", 0, 0, 150))
            .scaleEffect(number("scale",1,0,5))
            .rotationEffect(.degrees(Double(number("angle",0,-3600,3600))))
            .opacity(Double(number("opacity",1,0,1)))
            .disabled(data["disabled"] as? Bool == true)
    }
}

