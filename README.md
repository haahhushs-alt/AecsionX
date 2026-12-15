# AecsionX · 2.2.0 测试版

在 iPhone 或 iPad 上编辑代码，实时预览 SwiftUI 界面，或通过 GitHub Actions 构建 IPA。支持 **iOS / iPadOS 16+**，构建号 **11**。

[测试版发布页](https://github.com/haahhushs-alt/AecsionX/releases/tag/v2.2.0-beta.1)　·　**[下载未签名 IPA](https://github.com/haahhushs-alt/AecsionX/releases/download/v2.2.0-beta.1/AecsionX-2.2.0-unsigned.ipa)**　·　**[下载 Xcode 工程 ZIP](https://github.com/haahhushs-alt/AecsionX/releases/download/v2.2.0-beta.1/AecsionX-2.2.0-Xcode.zip)**　·　[SHA-256 校验](SHA256SUMS)

> 这是用于测试的 ARM64 交叉编译版本，尚未完成真机或 Xcode 验证。IPA 需要自行签名。旧用户请先备份项目，避免卸载导致数据丢失。

## 快速体验

1. 启动后点「进入编辑器」。首次启动会打开计数器，点 ▶ 运行。
2. 点「+ 1」三次，再改标题。预览应保留计数，重新点 ▶ 会重置。拖动分隔条调整预览大小。
3. 点项目名 → 新建项目 → SwiftUI，试试待办列表和个人资料。点「＋」添加文件。
4. 点「… → 设置」调整主题、字号和行号。外接键盘可用 ⌘R 运行、⌘F 查找、⌘1 切换文件栏。

**[浏览源码](AecsionX/)　·　[完整使用指南](AecsionX/README.md)　·　[第三方组件与许可](AecsionX/NOTICE.txt)**

SwiftUI 预览在本机解释部分语法。随附 IPA 使用 UIKit 渲染，Apple SDK 工程还包含 SwiftUI 渲染器。Python、C、C++、JavaScript、TypeScript、Lua 和 SQL 可在本机运行当前文件，标准库支持有限。HTML 项目可编辑、导出或云端构建。

## 安装 AecsionX

| 你手里的文件 | 用途 |
| --- | --- |
| `AecsionX-2.2.0-Xcode.zip` | 在 Mac 上用 Xcode 打开源码，构建并运行 AecsionX |
| `AecsionX-2.2.0-unsigned.ipa` | 供已有 iOS 签名环境的测试者使用，无法直接点击安装 |

### 用 Xcode 运行

1. 在 Mac 上解压源码包，打开 AecsionX/AecsionX.xcodeproj，选中 AecsionX 应用目标。最低系统要求可在目标的 **Minimum Deployments** 中查看。

2. 在 Xcode 工具栏选择运行设备。如果工程的依赖支持模拟器，可先选 iPhone 或 iPad 模拟器。使用真机时，先将设备与 Mac 配对，按系统提示开启开发者模式。

3. 真机运行前，在 Xcode 设置中添加 Apple 账户。进入应用目标的 **Signing & Capabilities**，启用自动签名，选择自己的 **Team**。如果应用标识冲突，把 **Bundle Identifier** 改为自己唯一的标识。

4. 按 **⌘R** 构建并启动。首次运行后，确认能打开项目列表和编辑器。

[Apple 官方运行指南](https://developer.apple.com/documentation/xcode/running-your-app-on-simulated-or-physical-devices)

### 用 IPA 测试

将未签名 IPA 导入你信任的 iOS 签名工具，使用适用于目标设备的证书和描述文件签名，再通过该工具安装。没有签名环境时，建议使用上面的 Xcode 方式。请勿向他人提供 Apple 账户密码、证书私钥或验证码。

## 第一个项目

1. 点编辑器顶部的**项目名称**，新建一个 SwiftUI 项目，例如“计数器”。已有项目可从同一菜单切换或导入。

2. 在文件列表打开定义 `ContentView` 的 Swift 文件。iPad 宽屏可直接用侧栏，iPhone 或窄屏分屏可从文件列表弹窗选择。要添加文件，点项目名旁的 **＋**。

3. 保留应用入口，用下面的示例替换原有的 `ContentView` 定义。若文件已导入 SwiftUI，保留一行 `import SwiftUI` 即可。

```swift
import SwiftUI

struct ContentView: View {
    @State private var count = 0

    var body: some View {
        VStack {
            Text("已点击 \(count) 次")
            Button("加一") {
                count += 1
            }
            Button("归零") {
                count = 0
            }
        }
    }
}
```

4. 从工具栏或更多菜单打开实时预览。预期初始值为 0，点三次“加一”后显示“已点击 3 次”，点“归零”后回到 0。

5. 把“加一”改成“再来一次”，观察预览中的按钮文字是否更新。

预览适合快速检查界面和交互。完整的 Swift 编译、设备权限、硬件功能和最终运行效果仍需通过实际构建验证。

## 项目和文件

- **切换项目**时先确认顶部项目名称，再从文件列表选择要修改的文件。
- **导入项目**时，从项目菜单进入导入，在系统文件选择器中选择可用的项目文件。若无法选择，检查文件格式和是否已下载到本机。
- **本地运行**时，打开对应的源文件，使用运行操作查看输出或报错。不同语言的语法和依赖支持范围可能不同。先用简单示例测试，再加入第三方依赖。
- **调整设置**时，打开工具栏的系统菜单。窄屏下优先在更多菜单查找未直接显示的操作。

## AI 编程

1. 打开要修改的文件，先保留原文副本。点 ✨ 或「… → AI 编程 → 连接 AI」。可尝试 ChatGPT 授权，或设置可信的 HTTPS API 地址、模型 ID 和 API Key。默认仅发送当前文件，切到「整个项目」前请移除敏感信息。

2. 说明要改哪个界面、想看到的结果和需要保留的行为。

   > 给计数器增加一个“减一”按钮，数字最低为 0。保留“加一”和“归零”，只修改 ContentView。

3. 点「看差异」，检查改动并确认「应用修改」。重新打开预览，先在 0 时点“减一”，再依次点“加一”“减一”，两次检查结果都应为 0。

4. 使用在线服务前确认允许发送相关代码。请勿把密钥、用户资料或签名文件放进提示词。第三方服务可能单独计费。

## 云端构建

下面的操作用于打包**你正在编辑的项目**。如果只是想预览界面，可跳过本节。

1. 进入「… → 构建 → GitHub」。使用启用 Device Flow 的 OAuth App Client ID，或只授权给自己私有仓库 `RunIPA-Cloud` 的细粒度令牌。确认 GitHub Actions 已启用。
2. 选择「云端编译 IPA」构建当前项目。「构建 AecsionX 本体」会构建编辑器本身。确认前请检查上传范围和费用。源码会保留在远端历史中。
3. 打开「构建记录」查看任务。若失败，在 GitHub Actions 中展开第一个失败步骤查看日志。
4. 构建成功并上传产物后，在运行摘要的 **Artifacts** 区域下载产物。若下载的是压缩包，先解压再检查 IPA。未签名的 IPA 仍需签名。

不要把访问令牌、AI 密钥、私钥或描述文件提交到公开仓库。使用云端服务前请检查自己的用量额度和费用设置。

[GitHub 官方构建产物下载指南](https://docs.github.com/en/actions/how-tos/manage-workflow-runs/download-workflow-artifacts)

## 常见问题

| 现象 | 建议 |
| --- | --- |
| 下载后找不到 App | GitHub 的 Download ZIP 下载仓库内容。使用源码需要 Xcode，真机安装请先确认有已签名的 IPA。 |
| Xcode 提示签名失败 | 检查 Team、Bundle Identifier、设备配对和描述文件是否匹配。 |
| 找不到文件侧栏 | 在窄屏布局打开文件列表弹窗，或增大分屏宽度。 |
| 预览空白或无变化 | 确认打开了正确项目和文件，检查括号、引号以及是否重复定义视图，再用上面的最小示例排查。 |
| AI 没有返回结果 | 检查网络、服务配置和账号额度。分享报错截图前遮住凭据。 |
| 构建完成但找不到 IPA | 检查是否选对了本次运行，以及工作流是否成功执行打包和上传产物的步骤。 |

## 反馈测试问题

请[提交测试反馈](https://github.com/haahhushs-alt/AecsionX/issues/new)。建议标题写明出错操作，例如“iPad 分屏时无法打开文件列表”。请附上以下信息。

- AecsionX 版本、设备型号和系统版本
- 操作步骤、预期结果、实际结果
- 可复现问题的最小代码或已遮盖隐私信息的截图

请勿在公开反馈中粘贴完整的私人项目、访问令牌或签名资料。

