#if __has_include(<UIKit/UIKit.h>)
#import <UIKit/UIKit.h>
#import <JavaScriptCore/JavaScriptCore.h>
#import <QuartzCore/QuartzCore.h>
#import <Security/Security.h>
#else
#import "compat.h"
#endif

#import "Workspace.h"
#import "Connection.h"

@interface PBApp : UIResponder <UIApplicationDelegate>
@end
@implementation PBApp
@end

@interface AXLaunch : UIViewController
@property(copy) void (^enter)(BOOL);
@property(copy) void (^backup)(void);
@property(copy) NSString *info;
@property(strong) UIView *content;
@property(strong) UIImageView *mark;
@property(strong) UILabel *titleLabel,*detail;
@property(strong) UIButton *openButton,*recoveryButton;
@end
@implementation AXLaunch
-(void)viewDidLoad{
    [super viewDidLoad];
    self.view.backgroundColor=UIColor.systemBackgroundColor;
    self.content=[UIView new];pin(self.content,self.view);
    self.mark=[UIImageView new];self.mark.image=[UIImage imageNamed:@"Icon60"]?:[UIImage imageNamed:@"Icon76"];
    self.mark.contentMode=UIViewContentModeScaleAspectFit;self.mark.clipsToBounds=YES;
    self.titleLabel=[UILabel new];self.titleLabel.text=@"AecsionX";self.titleLabel.textAlignment=1;
    self.titleLabel.font=[UIFont systemFontOfSize:34 weight:.4];
    self.detail=[UILabel new];self.detail.text=self.info;self.detail.numberOfLines=4;
    self.detail.textColor=UIColor.secondaryLabelColor;self.detail.textAlignment=1;
    self.detail.font=[UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
    self.openButton=[UIButton buttonWithType:UIButtonTypeSystem];
    [self.openButton setTitle:@"进入编辑器" forState:0];
    [self.openButton setTitleColor:UIColor.whiteColor forState:0];
    self.openButton.backgroundColor=UIColor.systemBlueColor;self.openButton.layer.cornerRadius=15;
    self.openButton.titleLabel.font=[UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
    [self.openButton addTarget:self action:@selector(enterNow) forControlEvents:UIControlEventTouchUpInside];
    self.recoveryButton=[UIButton buttonWithType:UIButtonTypeSystem];
    [self.recoveryButton setTitle:@"恢复项目" forState:0];
    [self.recoveryButton addTarget:self action:@selector(recovery) forControlEvents:UIControlEventTouchUpInside];
    [self.content addSubview:self.mark];[self.content addSubview:self.titleLabel];[self.content addSubview:self.detail];
    [self.content addSubview:self.openButton];[self.content addSubview:self.recoveryButton];
}
-(void)viewDidLayoutSubviews{
    [super viewDidLayoutSubviews];
    CGFloat w=self.content.bounds.size.width,h=self.content.bounds.size.height;
    CGFloat width=MIN(MAX(0,w-48),340),x=(w-width)/2;
    CGFloat icon=h>=390?88:0,space=icon?24:8;
    CGSize text=[self.detail sizeThatFits:(CGSize){width,110}];
    CGFloat label=MIN(MAX(0,h-icon-168-2*space),text.height+4);
    CGFloat y=MAX(0,(h-icon-label-150-2*space)*.45);
    self.mark.hidden=!icon;self.mark.layer.cornerRadius=icon*.225;
    self.mark.frame=CGRectMake((w-icon)/2,y,icon,icon);
    y+=icon+space;self.titleLabel.frame=CGRectMake(x,y,width,42);y+=48;
    self.detail.frame=CGRectMake(x,y,width,label);y+=label+space;
    self.openButton.frame=CGRectMake(x,y,width,52);
    self.recoveryButton.frame=CGRectMake(x,y+56,width,46);
}
-(void)enterNow{if(self.enter)self.enter(NO);}
-(void)recovery{
    UIAlertController *a=[UIAlertController alertControllerWithTitle:@"项目恢复" message:@"安全模式会使用独立草稿，不会覆盖原项目。备份包含所有项目源码和本机设置，请妥善保管。" preferredStyle:UIAlertControllerStyleAlert];
    [a addAction:[UIAlertAction actionWithTitle:@"导出旧项目备份" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(saveBackup) withObject:nil afterDelay:.45];}]];
    [a addAction:[UIAlertAction actionWithTitle:@"使用安全模式" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(safeMode) withObject:nil afterDelay:.45];}]];
    [a addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
    [self presentViewController:a animated:YES completion:nil];
}
-(void)safeMode{if(self.enter)self.enter(YES);}
-(void)saveBackup{if(self.backup)self.backup();}
@end

@interface PBScene : UIResponder <UIWindowSceneDelegate>
@property(nonatomic,strong) UIWindow *window;
@property(nonatomic,copy) NSString *limitedToken;
@property(nonatomic,strong) JSContext *context;
@property(nonatomic,strong) NSOperationQueue *jobs;
-(void)process:(NSDictionary*)args replyHandler:(void(^)(id,NSString*))reply;
@property(nonatomic,strong) AXConnection *ai;
@property(nonatomic,strong) AXEditor *editor;
@property BOOL safeMode;
@property(copy) NSString *phase;
-(void)start:(BOOL)safe;
-(void)save:(NSURL*)file;
-(void)openEditor;
@end
@implementation PBScene
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)opts {
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
    [self launchScreen:@""];
    [self.window makeKeyAndVisible];
}
-(NSURL*)dataURL:(BOOL)safe{
    NSURL *dir=[[NSFileManager defaultManager] URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
    return [dir URLByAppendingPathComponent:safe?@"AecsionX-safe.json":@"AecsionX-v2.json" isDirectory:NO];
}
-(void)launchScreen:(NSString*)error{
    __weak PBScene *weak=self;
    AXLaunch *start=[AXLaunch new];
    BOOL interrupted=[NSUserDefaults.standardUserDefaults boolForKey:@"AX211Starting"];
    NSString *summary=error.length?error:interrupted?@"上次启动未完成。请先恢复并备份项目。":@"2.2.0";
    start.info=summary;
    start.enter=^(BOOL safe){[weak start:safe];};
    start.backup=^{
        NSURL *db=[weak dataURL:NO];
        if(db&&[NSFileManager.defaultManager fileExistsAtPath:db.path])[weak save:db];
        else [weak launchScreen:@"当前安装中未找到旧项目文件。请检查签名使用的应用标识。"];
    };
    self.window.rootViewController=start;
}
-(void)settled{
    if(self.editor.model&&self.window)[NSUserDefaults.standardUserDefaults setBool:NO forKey:@"AX211Starting"];
}
-(void)start:(BOOL)safe{
    [NSUserDefaults.standardUserDefaults setBool:YES forKey:@"AX211Starting"];
    self.safeMode=safe;self.phase=@"创建编辑器";
    @try{
    self.editor=[AXEditor new];
    self.editor.safeMode=safe;
    self.context=[JSContext new];
    self.jobs=[NSOperationQueue new];self.jobs.maxConcurrentOperationCount=1;
    self.editor.engine=self.context;
    self.window.rootViewController=[[UINavigationController alloc] initWithRootViewController:self.editor];
    self.phase=@"加载原生界面";
    [self.editor view];
    self.phase=@"读取工作区";
    [self openEditor];
    if(!self.editor.model||self.context.exception){
        [self launchScreen:@"无法加载工作区。请先导出备份，再用安全模式打开。"];return;
    }
    [self performSelector:@selector(settled) withObject:nil afterDelay:3.0];
    }@catch(NSException *exception){
        [self launchScreen:[NSString stringWithFormat:@"启动中断 · %@ · %@\n请用恢复菜单备份项目。",self.phase,exception.name]];
    }
}
-(void)fire:(NSNumber*)timer{[self.context[@"axTimer"] callWithArguments:@[timer]];}
-(void)openEditor{
    __weak PBScene *weak=self;
    NSURL *db=[self dataURL:self.safeMode];
    if(!db)return;
    JSContext *ctx=self.context;
    ctx[@"nativeResource"]=^NSString*(NSString *name){
        if(!eq(name,@"editor")&&!eq(name,@"py")&&!eq(name,@"ts")&&!eq(name,@"sql")&&!eq(name,@"cpp")&&!eq(name,@"lua"))return @"";
        NSURL *loc=[NSBundle.mainBundle URLForResource:name withExtension:@"axres"];
        if(!loc)return @"";
        return [[NSData dataWithContentsOfURL:loc] base64EncodedStringWithOptions:0]?:@"";
    };
    ctx[@"nativeColdStart"]=self.safeMode?@"safe":@"normal";
    ctx[@"nativeRead"]=^NSString*{
        if(![NSFileManager.defaultManager fileExistsAtPath:db.path])return @"";
        NSString *contents=[NSString stringWithContentsOfURL:db encoding:NSUTF8StringEncoding error:NULL];
        return contents.length?contents:@"!";
    };
    ctx[@"nativeWrite"]=^BOOL(NSString *s){return [s writeToURL:db atomically:YES encoding:NSUTF8StringEncoding error:NULL];};
    ctx[@"axRenderer"]=^NSString*{return weak.editor.swiftHost?@"SwiftUI":@"UIKit";};
    ctx[@"nativeID"]=^NSString*{return NSUUID.UUID.UUIDString;};
    ctx[@"nativeDelay"]=^(NSNumber *tag,double ms){[weak performSelector:@selector(fire:) withObject:tag afterDelay:ms/1000.0];};
    ctx[@"nativePost"]=^(NSString *json,NSNumber *number){
        NSDictionary *args=[NSJSONSerialization JSONObjectWithData:[json dataUsingEncoding:NSUTF8StringEncoding] options:0 error:NULL];
        if(![args isKindOfClass:[NSDictionary class]])return;
        [weak process:args replyHandler:^(id value,NSString *error){
            if(!number.integerValue)return;
            [[NSOperationQueue mainQueue] addOperationWithBlock:^{
                [weak.context[@"axReply"] callWithArguments:@[number,value?:@"",error?:@""]];
            }];
        }];
    };
    NSURL *entry=[NSBundle.mainBundle URLForResource:@"Engine" withExtension:@"js"];
    NSString *js=[NSString stringWithContentsOfURL:entry encoding:NSUTF8StringEncoding error:NULL];
    self.phase=@"初始化项目服务";
    if(js)[ctx evaluateScript:js];
    if(!self.editor.model||ctx.exception)[self.editor message:ctx.exception.toString?:@"未能加载编辑器资源。"];
}
-(void)sceneDidDisconnect:(UIScene*)scene{
    [self.ai stop];self.ai=nil;self.context=nil;self.editor=nil;self.limitedToken=nil;self.window=nil;
}
-(void)process:(NSDictionary*)args replyHandler:(void(^)(id,NSString*))reply{
    NSString *op=args[@"op"],*path=args[@"path"];
    if([op hasPrefix:@"ai"]&&!self.ai){self.ai=[AXConnection new];self.ai.window=self.window;}
    if(eq(op,@"aiInit")){installCrypto(self.context);reply(@"ok",nil);return;}
    if(eq(op,@"aiLogin")){[self.ai login:args reply:reply];return;}
    if(eq(op,@"aiHTTP")){[self.ai http:args reply:reply];return;}
    if(eq(op,@"aiStop")){[self.ai stop];reply(@"",nil);return;}
    if(eq(op,@"script")){
        if(self.jobs.operationCount>0){reply(nil,@"上一任务还在结束，请稍后重试。");return;}
        [self.jobs addOperationWithBlock:^{
            @autoreleasepool{
                JSContext *worker=[JSContext new];
                [worker evaluateScript:args[@"program"]];
                if(!worker.exception){
                    [worker evaluateScript:[NSString stringWithFormat:@"self.onmessage({data:%@});void 0;",args[@"job"]]];
                }
                NSString *err=worker.exception.toString;
                if(err){reply(nil,err);return;}
                if(![worker[@"__finished"] toBool]){reply(nil,@"脚本未完成，暂不支持等待外部事件。");return;}
                NSString *result=[worker[@"__answer"] toString];reply(result.length?result:@"没有输出。",nil);
            }
        }];return;
    }

    if ([op isEqualToString:@"ui"]) {
        [self.editor receive:args];reply(@"ok",nil);return;
    }
    if ([op isEqualToString:@"forgetLimited"]) {
        self.limitedToken=nil;reply(@"ok",nil);return;
    }
    if ([op isEqualToString:@"limited"]) {
        if (self.window.rootViewController.presentedViewController) {reply(nil,@"请先关闭其他弹窗");return;}
        UIAlertController *alert=[UIAlertController alertControllerWithTitle:@"连接 RunIPA-Cloud"
            message:@"仅粘贴只授权给 RunIPA-Cloud 的 GitHub 细粒度令牌。仅本次会话使用。请勿输入账号密码。"
            preferredStyle:UIAlertControllerStyleAlert];
        __block UITextField *input=nil;
        [alert addTextFieldWithConfigurationHandler:^(UITextField *f){
            input=f;f.placeholder=@"github_pat_…";f.secureTextEntry=YES;
            f.autocorrectionType=UITextAutocorrectionTypeNo;f.autocapitalizationType=UITextAutocapitalizationTypeNone;
        }];
        [alert addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:^(UIAlertAction *action){
            input.text=@"";reply(@"cancel",nil);
        }]];
        [alert addAction:[UIAlertAction actionWithTitle:@"连接" style:UIAlertActionStyleDefault handler:^(UIAlertAction *action){
            NSString *secret=input.text;input.text=@"";
            if (![secret hasPrefix:@"github_pat_"] || [secret containsString:@"\n"] || [secret containsString:@"\r"] || [secret containsString:@" "]) {
                reply(nil,@"请粘贴完整的细粒度令牌，不要粘贴 Client ID 或密码");return;
            }
            self.limitedToken=secret;reply(@"ok",nil);
        }]];
        [self.window.rootViewController presentViewController:alert animated:YES completion:nil];
        return;
    }
    if ([op isEqualToString:@"copy"]) {
        [UIPasteboard generalPasteboard].string=args[@"text"];
        reply(@"ok",nil); return;
    }
    if ([op isEqualToString:@"credential"]) {
        #define Obj(v) ((__bridge id)(v))
        NSDictionary *q=@{Obj(kSecClass):Obj(kSecClassGenericPassword),Obj(kSecAttrService):@"RunIPA.OAuth",Obj(kSecAttrAccount):@"account"};
        if (args[@"value"]) {
            NSString *v=args[@"value"];
            SecItemDelete((__bridge CFDictionaryRef)q);
            if ([v isEqualToString:@""]) {reply(@"",nil);return;}
            NSDictionary *entry=@{Obj(kSecClass):Obj(kSecClassGenericPassword),Obj(kSecAttrService):@"RunIPA.OAuth",
                Obj(kSecAttrAccount):@"account", Obj(kSecAttrAccessible):Obj(kSecAttrAccessibleWhenUnlockedThisDeviceOnly),
                Obj(kSecValueData):[v dataUsingEncoding:NSUTF8StringEncoding]};
            if (SecItemAdd((__bridge CFDictionaryRef)entry,NULL)) reply(nil,@"钥匙串不可用，本次登录仅在当前会话生效");
            else reply(@"ok",nil);
        } else {
            NSDictionary *get=@{Obj(kSecClass):Obj(kSecClassGenericPassword),Obj(kSecAttrService):@"RunIPA.OAuth",
                Obj(kSecAttrAccount):@"account",Obj(kSecReturnData):Obj(kCFBooleanTrue)};
            CFTypeRef found=NULL;
            SecItemCopyMatching((__bridge CFDictionaryRef)get,&found);
            reply(found ? [[NSString alloc] initWithData:(__bridge_transfer NSData*)found encoding:NSUTF8StringEncoding] : @"",nil);
        }
        return;
    }
    if ([op isEqualToString:@"playground"]) {
        NSDictionary *files=args[@"files"];
        if (![files isKindOfClass:[NSDictionary class]] || !files[@"Package.swift"] || files.allKeys.count>81) {
            reply(nil,@"工程格式有误");return;
        }
        NSURL *temp=[[NSURL fileURLWithPath:NSTemporaryDirectory()] URLByAppendingPathComponent:[NSUUID UUID].UUIDString isDirectory:YES];
        NSURL *folder=[temp URLByAppendingPathComponent:@"AecsionXApp.swiftpm" isDirectory:YES];
        if (![[NSFileManager defaultManager] createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:NULL]) {
            reply(nil,@"创建工程目录失败");return;
        }
        NSArray *names=files.allKeys;
        for (NSUInteger i=0;i<names.count;i++){
            NSString *n=[names objectAtIndex:i];
            if (![n isKindOfClass:[NSString class]] || ![n hasSuffix:@".swift"] || [n containsString:@"/"] ||
                [n containsString:@".."] || [n hasPrefix:@"."] || ![files[n] isKindOfClass:[NSString class]]) {
                reply(nil,@"不支持的文件名");return;
            }
            NSURL *dest=[folder URLByAppendingPathComponent:n isDirectory:NO];
            if (![[files[n] dataUsingEncoding:NSUTF8StringEncoding] writeToURL:dest atomically:YES]) {
                reply(nil,@"写入工程失败");return;
            }
        }
        [self save:folder];reply(@"ok",nil);return;
    }
    if (eq(op,@"zipPlayground")||eq(op,@"webZip")) {
        NSURL *to=[NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingString:eq(op,@"webZip")?@"AecsionX-Web.zip":@"AecsionX-Playground.zip"]];
        NSData *zip=[[NSData alloc] initWithBase64EncodedString:args[@"base64"] options:0];
        if (![zip writeToURL:to atomically:YES]) {reply(nil,@"无法保存压缩包");return;}
        [self save:to];reply(@"ok",nil);return;
    }
    if ([op isEqualToString:@"export"]) {
        NSURL *to=[NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingString:@"AecsionX-project.json"]];
        if (![[args[@"text"] dataUsingEncoding:NSUTF8StringEncoding] writeToURL:to atomically:YES]) {reply(nil,@"无法保存文件");return;}
        [self save:to];reply(@"ok",nil);return;
    }
    NSURL *url=[NSURL URLWithString:path];
    if ([op isEqualToString:@"open"] && [url.scheme isEqualToString:@"https"] && [url.host isEqualToString:@"github.com"]) {
        [[UIApplication sharedApplication] openURL:url options:[NSDictionary new] completionHandler:nil];
        reply(@"ok",nil);return;
    }
    BOOL oauth=[path isEqualToString:@"/login/device/code"] || [path isEqualToString:@"/login/oauth/access_token"];
    BOOL valid=[path hasPrefix:@"/repos/"] || [path isEqualToString:@"/user"] || [path isEqualToString:@"/user/repos"];
    if (![op isEqualToString:@"api"] || !(oauth || valid)) {reply(nil,@"地址无效");return;}
    NSString *base=oauth ? @"https://github.com" : @"https://api.github.com";
    NSString *address=[base stringByAppendingString:path];
    BOOL device=[path isEqualToString:@"/login/device/code"];
    if (device) {
        NSString *query=args[@"publicQuery"];
        if (![query hasPrefix:@"client_id="]) {reply(nil,@"缺少 Client ID");return;}
        address=[[address stringByAppendingString:@"?"] stringByAppendingString:query];
    }
    NSMutableURLRequest *req=[NSMutableURLRequest requestWithURL:[NSURL URLWithString:address]];
    req.timeoutInterval=40;
    req.cachePolicy=NSURLRequestReloadIgnoringLocalCacheData;
    [req setValue:@"AecsionX-iOS" forHTTPHeaderField:@"User-Agent"];
    if (oauth) [req setValue:@"application/json" forHTTPHeaderField:@"Accept"];
    else {
    [req setValue:@"application/vnd.github+json" forHTTPHeaderField:@"Accept"];
    [req setValue:@"2026-03-10" forHTTPHeaderField:@"X-GitHub-Api-Version"];
    NSString *key=args[@"token"];
    if (args[@"limited"]) {
        BOOL allowed=[path isEqualToString:@"/user"] || ([path hasPrefix:@"/repos/"] && [path containsString:@"/RunIPA-Cloud"] && ![path containsString:@".."]);
        if (!allowed || !self.limitedToken) {reply(nil,@"请重新连接专用仓库");return;}
        key=self.limitedToken;
    }
    if (!key) {reply(nil,@"请先登录");return;}
    [req setValue:[@"Bearer " stringByAppendingString:key] forHTTPHeaderField:@"Authorization"];
    }
    if (oauth) {
        NSString *form=args[@"form"];
        if (![form isKindOfClass:[NSString class]] || ![form hasPrefix:(device ? @"scope=" : @"client_id=")]) {
            reply(nil,@"缺少 GitHub 登录信息");return;
        }
        req.HTTPMethod=@"POST";
        req.HTTPBody=[form dataUsingEncoding:NSUTF8StringEncoding];
        [req setValue:@"application/x-www-form-urlencoded" forHTTPHeaderField:@"Content-Type"];
    } else if (args[@"data"]) {
        req.HTTPMethod=[args[@"method"] isEqualToString:@"PUT"] ? @"PUT" : @"POST";
        req.HTTPBody=[NSJSONSerialization dataWithJSONObject:args[@"data"] options:0 error:NULL];
        [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    }
    NSURLSession *s=[NSURLSession sessionWithConfiguration:[NSURLSessionConfiguration ephemeralSessionConfiguration]];
    [[s dataTaskWithRequest:req completionHandler:^(NSData *data, NSURLResponse *response, NSError *err) {
        NSInteger status=[(NSHTTPURLResponse *)response statusCode];
        if (args[@"download"] && !err && status==200) {
            NSURL *to=[NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingString:@"AecsionX-Build.zip"]];
            BOOL ok=[data writeToURL:to atomically:YES];
            [[NSOperationQueue mainQueue] addOperationWithBlock:^{
                if (!ok) {reply(nil,@"无法保存文件");return;}
                [self save:to];
                reply(@{@"status":@(status),@"body":@"{}"},nil);
            }];
            return;
        }
        NSString *str=data ? [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding] : nil;
        [[NSOperationQueue mainQueue] addOperationWithBlock:^{
            if (err) reply(nil,err.localizedDescription);
            else {
                NSString *source=[(NSHTTPURLResponse*)response valueForHTTPHeaderField:@"X-GitHub-Request-Id"] ? @"yes" : @"no";
                reply(@{@"status":@(status),@"body":str ?: @"",@"gh":source,@"mime":response.MIMEType ?: @""},nil);
            }
        }];
    }] resume];
    [s finishTasksAndInvalidate];
}
- (void)save:(NSURL*)file {
    UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc] initForExportingURLs:@[file] asCopy:YES];
    [self.window.rootViewController presentViewController:picker animated:YES completion:nil];
}
@end

int main(int argc, char **argv) {
    @autoreleasepool {return UIApplicationMain(argc,argv,nil,@"PBApp");}
}
