// UIKit sheet. Requests, edits, and undo are separate user actions.
@interface AXChat:UIViewController
@property(weak) AXEditor *owner;
@property(strong) NSDictionary *data;
@property(strong) UIView *stack;
@property(strong) UITextView *logView,*composer;
@property(strong) UILabel *service;
@property(strong) UIToolbar *bar;
@property BOOL reviewing;
@end
@implementation AXChat
-(void)viewDidLoad{
    [super viewDidLoad];self.view.backgroundColor=UIColor.systemBackgroundColor;
    self.stack=[UIView new];pin(self.stack,self.view);
    self.service=[UILabel new];self.service.font=[UIFont systemFontOfSize:13 weight:.2];
    self.service.textColor=UIColor.secondaryLabelColor;self.service.textAlignment=1;
    self.logView=[UITextView new];plainInput(self.logView);self.logView.editable=NO;
    self.logView.textContainerInset=UIEdgeInsetsMake(16,18,24,18);
    self.composer=[UITextView new];plainInput(self.composer);self.composer.font=[UIFont systemFontOfSize:16 weight:0];
    self.composer.accessibilityLabel=@"告诉 AI 想改什么";
    self.composer.backgroundColor=UIColor.secondarySystemBackgroundColor;
    self.composer.layer.cornerRadius=16;self.composer.clipsToBounds=YES;
    self.composer.textContainerInset=UIEdgeInsetsMake(10,10,10,10);
    self.bar=[UIToolbar new];
    [self.stack addSubview:self.service];[self.stack addSubview:self.logView];
    [self.stack addSubview:self.composer];[self.stack addSubview:self.bar];
    self.navigationItem.leftBarButtonItem=word(@"完成",self,@selector(closeChat));
    [self refresh];
}
-(void)viewDidLayoutSubviews{
    [super viewDidLayoutSubviews];
    CGFloat w=self.stack.bounds.size.width,h=self.stack.bounds.size.height,bar=44,box=self.reviewing?0:MIN(106,MAX(40,h*.21));
    self.service.frame=CGRectMake(14,0,MAX(0,w-28),30);
    self.logView.frame=CGRectMake(0,30,w,MAX(0,h-30-bar-box-8));
    self.composer.frame=CGRectMake(12,h-bar-box-4,MAX(0,w-24),box);
    self.bar.frame=CGRectMake(0,h-bar,w,bar);
}
-(void)cmd:(NSString*)cmd{[self.owner send:@{@"action":@"ai",@"cmd":cmd}];}
-(void)refresh{
    if(!self.stack||!self.data)return;
    NSString *delta=self.data[@"review"];
    BOOL busy=[self.data[@"working"] boolValue],ready=[self.data[@"ready"] boolValue];
    if(!delta.length)self.reviewing=NO;
    self.title=self.reviewing?@"审阅修改":@"AI 编程";
    self.service.text=self.reviewing?@"− 删除    + 新增    ·    仅修改本机项目":self.data[@"label"];
    self.navigationItem.rightBarButtonItems=busy?nil:@[symbol(@"slider.horizontal.3",@"连接与设置",self,@selector(settings)),symbol(@"arrow.uturn.backward.circle",@"撤销上次 AI 修改",self,@selector(undoChange))];
    if(!busy&&(![self.data[@"undo"] boolValue]||self.reviewing))self.navigationItem.rightBarButtonItems=@[symbol(@"slider.horizontal.3",@"连接与设置",self,@selector(settings))];
    self.logView.font=self.reviewing?mono(14):[UIFont systemFontOfSize:16 weight:0];
    self.logView.text=self.reviewing?delta:self.data[@"transcript"];
    self.composer.hidden=self.reviewing;self.composer.editable=!busy;
    if(self.reviewing){
        self.bar.items=@[word(@"返回",self,@selector(review)),space(),word(@"放弃",self,@selector(discard)),space(),word(@"应用修改",self,@selector(applyChanges))];
        self.logView.contentOffset=(CGPoint){0,0};
    }else{
        UIBarButtonItem *scope=word([self.data[@"whole"] boolValue]?@"整个项目":@"当前文件",self,@selector(scope));scope.enabled=!busy;
        UIBarButtonItem *next=busy?word(@"停止",self,@selector(stopAI)):delta.length?word(@"看差异",self,@selector(review)):ready?word(@"发送",self,@selector(askAI)):word(@"连接 AI",self,@selector(settings));
        self.bar.items=@[scope,space(),symbol(@"keyboard.chevron.compact.down",@"收起键盘",self,@selector(hideKeyboard)),space(),next];
        if(self.logView.text.length)[self.logView scrollRangeToVisible:NSMakeRange(self.logView.text.length-1,1)];
    }
    [self.view setNeedsLayout];
}
-(void)hideKeyboard{[self.view endEditing:YES];}
-(void)closeChat{[self hideKeyboard];[self dismissViewControllerAnimated:YES completion:nil];}
-(void)scope{[self cmd:@"scope"];}
-(void)stopAI{[self cmd:@"stop"];}
-(void)review{[self hideKeyboard];self.reviewing=!self.reviewing;[self refresh];}
-(void)discard{[self cmd:@"discard"];}
-(UIAlertController*)dialog:(NSString*)title body:(NSString*)body{
    UIAlertController *a=[UIAlertController alertControllerWithTitle:title message:body preferredStyle:UIAlertControllerStyleAlert];
    [a addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:nil]];
    return a;
}
-(void)confirm:(NSString*)title text:(NSString*)msg command:(NSString*)key{
    UIAlertController *a=[self dialog:title body:msg];NSString *input=self.composer.text?:@"";
    [a addAction:[UIAlertAction actionWithTitle:@"确认" style:UIAlertActionStyleDefault handler:^(UIAlertAction *x){
        if(eq(key,@"send")){self.composer.text=@"";[self.owner send:@{@"action":@"ai",@"cmd":key,@"text":input}];}
        else [self cmd:key];
    }]];
    [self presentViewController:a animated:YES completion:nil];
}
-(void)applyChanges{[self confirm:@"应用这组修改？" text:@"确认已检查代码和删除项。保存后可撤销最近一次 AI 修改。" command:@"apply"];}
-(void)undoChange{[self confirm:@"撤销上次 AI 修改？" text:@"将还原修改前的文件。" command:@"undo"];}
-(void)askAI{
    if(!self.composer.text.length){[self.composer becomeFirstResponder];return;}
    NSString *body=[NSString stringWithFormat:@"%@\n将向 %@ 发送%@、本次问题和相同范围的近期对话。请先移除隐私和密钥。\n%@",self.data[@"label"],self.data[@"host"],self.data[@"scope"],[self.data[@"plan"] boolValue]?@"使用 ChatGPT 授权额度。若已允许应用使用点数，用尽订阅额度后可能消耗点数。":@"由 API 服务商单独计费。"];
    [self confirm:@"发送给 AI？" text:body command:@"send"];
}
-(void)apiSettings{
    UIAlertController *a=[self dialog:@"自定义 API" body:@"使用可信的 HTTPS 接口。支持 /v1、/chat/completions 或 /responses。密钥仅本次会话有效。切换服务会清空对话和撤销记录。"];
    NSArray *labels=@[@"https://api.openai.com/v1",@"模型 ID",@"API Key"];
    for(NSInteger i=0;i<3;i++)[a addTextFieldWithConfigurationHandler:^(UITextField *f){
        f.autocapitalizationType=0;f.autocorrectionType=1;f.secureTextEntry=i==2;f.placeholder=labels[i];
        if(i==0){NSString *url=self.data[@"endpoint"];f.text=url.length?url:labels[0];}
        if(i==1)f.text=self.data[@"model"];
    }];
    __weak UIAlertController *weak=a;
    [a addAction:[UIAlertAction actionWithTitle:@"使用 API" style:0 handler:^(UIAlertAction *x){
        NSArray *inputs=weak.textFields;NSMutableArray *vals=[NSMutableArray new];
        for(NSInteger i=0;i<3;i++){UITextField *f=inputs[i];[vals addObject:f.text?:@""];f.text=@"";}
        [self.owner send:@{@"action":@"ai",@"cmd":@"api",@"values":vals}];
    }]];
    [self presentViewController:a animated:YES completion:nil];
}
-(void)models{
    UIAlertController *a=[self dialog:@"选择模型" body:@"来自当前账号的可用列表"];
    NSArray *models=self.data[@"models"];
    for(NSUInteger i=0;i<models.count;i++){
        NSDictionary *m=models[i];
        [a addAction:[UIAlertAction actionWithTitle:m[@"name"] style:0 handler:^(UIAlertAction *x){
            [self.owner send:@{@"action":@"ai",@"cmd":@"model",@"text":m[@"slug"]}];
        }]];
    }
    [self presentViewController:a animated:YES completion:nil];
}
-(void)settings{
    [self hideKeyboard];
    UIAlertController *a=[self dialog:@"AI 编程" body:@"请使用个人 Plus 或 Pro，并选择个人空间。能否使用订阅由 OpenAI 授权决定。不会自动切换到付费 API。重新连接会清空对话和撤销记录。"];
    [a addAction:[UIAlertAction actionWithTitle:@"Continue with ChatGPT" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(login) withObject:nil afterDelay:.4];}]];
    if([self.data[@"registered"] boolValue])[a addAction:[UIAlertAction actionWithTitle:@"切换个人账号" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(fresh) withObject:nil afterDelay:.4];}]];
    if([self.data[@"plan"] boolValue])[a addAction:[UIAlertAction actionWithTitle:@"选择模型" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(models) withObject:nil afterDelay:.4];}]];
    [a addAction:[UIAlertAction actionWithTitle:@"自定义 API" style:0 handler:^(UIAlertAction *x){[self performSelector:@selector(apiSettings) withObject:nil afterDelay:.4];}]];
    [a addAction:[UIAlertAction actionWithTitle:@"清空本项目对话和待审修改" style:2 handler:^(UIAlertAction *x){[self cmd:@"clear"];}]];
    if([self.data[@"ready"] boolValue])[a addAction:[UIAlertAction actionWithTitle:@"断开连接" style:2 handler:^(UIAlertAction *x){[self cmd:@"logout"];}]];
    [self presentViewController:a animated:YES completion:nil];
}
-(void)login{[self cmd:@"login"];}
-(void)fresh{[self cmd:@"fresh"];}
@end
