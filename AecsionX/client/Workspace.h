// Compiled in the application target. No web controls are used for editing.
static BOOL eq(NSString *a,NSString *b){return [a isEqualToString:b];}
static UIFont *mono(CGFloat size){return [UIFont monospacedSystemFontOfSize:size weight:0];}
static UIBarButtonItem *space(void){return [[UIBarButtonItem alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemFlexibleSpace target:nil action:NULL];}
static UIBarButtonItem *symbol(NSString *name,NSString *label,id owner,SEL action){
    UIImage *image=[UIImage systemImageNamed:name];
    UIBarButtonItem *item=image?[[UIBarButtonItem alloc] initWithImage:image style:UIBarButtonItemStylePlain target:owner action:action]:[[UIBarButtonItem alloc] initWithTitle:label style:0 target:owner action:action];
    item.accessibilityLabel=label;return item;
}
static UIBarButtonItem *word(NSString *name,id owner,SEL action){return [[UIBarButtonItem alloc] initWithTitle:name style:UIBarButtonItemStylePlain target:owner action:action];}
static void pin(UIView *child,UIView *parent){
    child.translatesAutoresizingMaskIntoConstraints=NO;[parent addSubview:child];
    UILayoutGuide *safe=parent.safeAreaLayoutGuide;
    [child.topAnchor constraintEqualToAnchor:safe.topAnchor].active=YES;
    [child.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor].active=YES;
    [child.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor].active=YES;
    [child.bottomAnchor constraintEqualToAnchor:parent.keyboardLayoutGuide.topAnchor].active=YES;
}
static void plainInput(UITextView *text){
    text.autocapitalizationType=0;text.autocorrectionType=1;text.spellCheckingType=1;
    text.smartQuotesType=1;text.smartDashesType=1;text.smartInsertDeleteType=1;
    text.textColor=UIColor.labelColor;text.keyboardDismissMode=UIScrollViewKeyboardDismissModeInteractive;
    text.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    if([text respondsToSelector:@selector(setFindInteractionEnabled:)])text.findInteractionEnabled=YES;
}
#import "NativePreview.h"
#if __has_include(<UIKit/UIKit.h>)
@protocol AXSwiftRendering
-(void)applyTree:(NSDictionary*)tree animated:(BOOL)animate callback:(void(^)(NSString*,id))event;
@end
#endif
@class AXEditor;
@interface AXList:UITableViewController
@property(copy) NSArray *groups,*headers;
@property BOOL browser;
-(void)choose:(NSString*)key;
-(void)configureRows:(NSArray*)rows;
-(void)updateHeader;
@property(weak) AXEditor *owner;
@property BOOL docked;
@end
@interface AXDocument:UIViewController
@property(copy) NSString *body;
@property(strong) UITextView *area;
@property(weak) AXEditor *owner;
@property BOOL input;
@end
@interface AXGutter:UIView
@property(weak) UITextView *editor;
@property(copy) NSArray *starts;
@property NSUInteger current;
@end
@interface AXCanvas:UIView
@property(weak) AXEditor *owner;
@end
@class AXChat;
@interface AXEditor:UIViewController<UITextViewDelegate,UIDocumentPickerDelegate>
@property(strong) JSContext *engine;
@property(strong) AXPreview *runtime;
@property(strong) UIViewController *swiftHost;
@property(strong) UILabel *issue;
@property(strong) AXCanvas *canvas;
@property(strong) AXList *side;
@property(strong) AXGutter *gutter;
@property(strong) UITextView *code,*output;
@property(strong) UIToolbar *panelBar;
@property(strong) UIBarButtonItem *captionItem;
@property(strong) UILabel *panelLabel,*notice;
@property(copy) NSString *cursorLabel;
@property BOOL compact;
@property(strong) UIView *divider,*grip,*hairline;
@property(strong) NSDictionary *model;
@property(copy) NSString *mode;
@property(strong) NSRegularExpression *tokens;
@property CGFloat fraction,initialFraction;
@property BOOL safeMode;
@property BOOL collapsed,expanded,stacked,changing,running;
@property(weak) UIAlertController *authDialog;
@property(weak) AXChat *chat;
-(void)receive:(NSDictionary*)data;
-(void)send:(NSDictionary*)data;
-(void)act:(NSString*)action;
-(void)arrange;
-(void)message:(NSString*)s;
@end

#import "Chat.h"
static UIMenu *AXMenu(NSString *title,NSString *icon,NSArray *children){
    return [UIMenu menuWithTitle:title image:icon?[UIImage systemImageNamed:icon]:nil
        identifier:nil options:title.length?0:UIMenuOptionsDisplayInline children:children];
}

// The same browser is docked on iPad and presented as a sheet in a narrow window.
@interface AXProjectHeader:UIView
@property(strong) UIButton *picker,*plus;
@property(strong) UILabel *name,*kind;
@property(strong) UIImageView *arrow;
@end
@implementation AXProjectHeader
-(instancetype)initWithFrame:(CGRect)frame{
    if((self=[super initWithFrame:frame])){
        self.picker=[UIButton buttonWithType:UIButtonTypeSystem];
        self.picker.showsMenuAsPrimaryAction=YES;
        self.name=[UILabel new];self.name.font=[UIFont systemFontOfSize:21 weight:.4];
        self.name.lineBreakMode=NSLineBreakByTruncatingMiddle;
        self.kind=[UILabel new];self.kind.font=[UIFont systemFontOfSize:13 weight:0];
        self.kind.textColor=UIColor.secondaryLabelColor;
        self.arrow=[UIImageView new];self.arrow.image=[UIImage systemImageNamed:@"chevron.up.chevron.down"];
        self.arrow.tintColor=UIColor.secondaryLabelColor;self.arrow.contentMode=UIViewContentModeScaleAspectFit;
        self.plus=[UIButton buttonWithType:UIButtonTypeSystem];
        [self.plus setImage:[UIImage systemImageNamed:@"plus"] forState:0];
        self.plus.accessibilityLabel=@"新建文件";
        [self addSubview:self.name];[self addSubview:self.kind];[self addSubview:self.arrow];
        [self addSubview:self.picker];[self addSubview:self.plus];
    }
    return self;
}
-(void)layoutSubviews{
    [super layoutSubviews];
    CGFloat w=self.bounds.size.width;
    CGFloat nw=MIN(MAX(0,w-98),([self.name sizeThatFits:(CGSize){1000,30}].width+1));
    self.name.frame=CGRectMake(20,16,nw,27);
    self.arrow.frame=CGRectMake(26+nw,22,12,15);
    self.kind.frame=CGRectMake(20,45,MAX(0,w-78),18);
    self.picker.frame=CGRectMake(8,7,MAX(0,w-64),62);
    self.plus.frame=CGRectMake(MAX(0,w-52),15,44,44);
}
@end

@implementation AXList
-(void)viewDidLoad {
    [super viewDidLoad];
    self.tableView.rowHeight=-1;self.tableView.estimatedRowHeight=50;
    if(self.browser){
        self.tableView.backgroundColor=self.docked?UIColor.secondarySystemBackgroundColor:UIColor.systemBackgroundColor;
        self.tableView.separatorStyle=UITableViewCellSeparatorStyleNone;
        AXProjectHeader *header=[[AXProjectHeader alloc] initWithFrame:CGRectMake(0,0,275,78)];
        [header.plus addTarget:self action:@selector(addFile) forControlEvents:UIControlEventTouchUpInside];
        self.tableView.tableHeaderView=header;
        [self updateHeader];
    }
    if(!self.docked)self.navigationItem.rightBarButtonItem=word(@"完成",self,@selector(close));
}
-(void)updateHeader{
    AXProjectHeader *header=(AXProjectHeader*)self.tableView.tableHeaderView;
    if(!header||!self.owner.model)return;
    NSDictionary *model=self.owner.model;
    header.name.text=model[@"name"];header.kind.text=model[@"language"];
    header.picker.accessibilityLabel=[NSString stringWithFormat:@"%@，切换项目",header.name.text?:@""];
    NSMutableArray *projects=[NSMutableArray array],*actions=[NSMutableArray array];
    NSArray *items=model[@"projects"];__weak AXList *weak=self;
    for(NSUInteger i=0;i<items.count;i++){
        NSDictionary *item=items[i];NSString *cmd=item[@"action"];
        UIAction *a=[UIAction actionWithTitle:item[@"title"] image:[UIImage systemImageNamed:item[@"icon"]] identifier:nil handler:^(UIAction *sender){[weak choose:cmd];}];
        if([item[@"selected"] boolValue])a.state=UIMenuElementStateOn;
        if([item[@"detail"] length])a.subtitle=item[@"detail"];
        if([cmd hasPrefix:@"switch:"])[projects addObject:a];else [actions addObject:a];
    }
    header.picker.menu=AXMenu(@"",nil,@[AXMenu(@"",nil,projects),AXMenu(@"",nil,actions)]);
    [header setNeedsLayout];
}
-(void)configureRows:(NSArray*)rows{
    NSMutableArray *groups=[NSMutableArray array],*titles=[NSMutableArray array],*group=nil;
    NSString *title=@"";
    for(NSUInteger i=0;i<rows.count;i++){
        NSDictionary *row=rows[i];
        if(![row[@"action"] length]){title=row[@"title"];group=nil;continue;}
        if(!group){group=[NSMutableArray array];[titles addObject:title];[groups addObject:group];}
        [group addObject:row];
    }
    self.groups=groups;self.headers=titles;
}
-(void)close{[self dismissViewControllerAnimated:YES completion:nil];}
-(void)addFile{[self choose:@"add"];}
-(void)toggleLines:(UISwitch*)sender{
    [self.owner send:@{@"action":@"lines",@"enabled":@(sender.isOn)}];
}
-(void)resizeCode:(UIStepper*)sender{
    NSString *size=[NSString stringWithFormat:@"%.0f",sender.value];
    [self.owner send:@{@"action":@"size",@"values":@[size]}];
    [self.tableView reloadData];
}
-(void)choose:(NSString*)key{
    AXEditor *owner=self.owner;
    if(self.docked)[owner act:key];else [self dismissViewControllerAnimated:YES completion:^{[owner act:key];}];
}
-(NSInteger)numberOfSectionsInTableView:(UITableView*)table{return self.groups.count;}
-(NSString*)tableView:(UITableView*)table titleForHeaderInSection:(NSInteger)section{
    if(section<0||(NSUInteger)section>=self.headers.count)return nil;
    NSString *title=self.headers[section];return title.length?title:nil;
}
-(NSInteger)tableView:(UITableView*)table numberOfRowsInSection:(NSInteger)section{
    if(section<0||(NSUInteger)section>=self.groups.count)return 0;
    NSArray *group=self.groups[section];return group.count;
}
-(NSDictionary*)item:(NSIndexPath*)path{
    if(path.section<0||(NSUInteger)path.section>=self.groups.count)return nil;
    NSArray *group=self.groups[path.section];
    return path.row>=0&&(NSUInteger)path.row<group.count?group[path.row]:nil;
}
-(UITableViewCell*)tableView:(UITableView*)table cellForRowAtIndexPath:(NSIndexPath*)path{
    NSDictionary *r=[self item:path];
    UITableViewCell *c=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleSubtitle reuseIdentifier:nil];
    if(!r)return c;
    NSString *key=r[@"action"];BOOL active=[r[@"selected"] boolValue];
    UIListContentConfiguration *content=self.browser?[UIListContentConfiguration sidebarCellConfiguration]:[UIListContentConfiguration subtitleCellConfiguration];
    content.text=r[@"title"];content.image=[UIImage systemImageNamed:r[@"icon"]];
    if(self.browser){
        content.textProperties.font=[UIFont preferredFontForTextStyle:active?UIFontTextStyleHeadline:UIFontTextStyleBody];
        content.textProperties.numberOfLines=1;content.textProperties.lineBreakMode=NSLineBreakByTruncatingMiddle;
        content.textProperties.color=active?UIColor.systemBlueColor:UIColor.labelColor;
        content.imageProperties.tintColor=active?UIColor.systemBlueColor:UIColor.secondaryLabelColor;
        content.directionalLayoutMargins=(NSDirectionalEdgeInsets){13,20,13,18};
        content.imageToTextPadding=10;
        UIBackgroundConfiguration *bg=[UIBackgroundConfiguration clearConfiguration];
        bg.backgroundInsets=(NSDirectionalEdgeInsets){2,8,2,8};bg.cornerRadius=10;
        bg.backgroundColor=active?[UIColor.systemBlueColor colorWithAlphaComponent:.12]:UIColor.clearColor;
        c.backgroundConfiguration=bg;
        if(active)c.accessibilityValue=@"当前文件";
    }else{
        if([r[@"detail"] length])content.secondaryText=r[@"detail"];
        content.secondaryTextProperties.numberOfLines=0;content.textProperties.numberOfLines=0;
        content.directionalLayoutMargins=(NSDirectionalEdgeInsets){12,16,12,16};
        if(eq(key,@"lines")){
            UISwitch *toggle=[UISwitch new];toggle.on=[self.owner.model[@"lines"] boolValue];
            toggle.accessibilityLabel=content.text;
            [toggle addTarget:self action:@selector(toggleLines:) forControlEvents:UIControlEventValueChanged];
            c.accessoryView=toggle;c.selectionStyle=UITableViewCellSelectionStyleNone;
        }else if(eq(key,@"font")){
            UIStepper *step=[UIStepper new];step.minimumValue=12;step.maximumValue=28;
            step.stepValue=1;step.value=[self.owner.model[@"font"] doubleValue];
            step.accessibilityLabel=content.text;
            content.secondaryText=[NSString stringWithFormat:@"%.0f pt",step.value];
            [step addTarget:self action:@selector(resizeCode:) forControlEvents:UIControlEventValueChanged];
            c.accessoryView=step;
        }else if([key hasPrefix:@"theme:"]){
            if(eq(key, [@"theme:" stringByAppendingString:self.owner.model[@"theme"]?:@"auto"]))c.accessoryType=UITableViewCellAccessoryCheckmark;
        }else if(active)c.accessoryType=UITableViewCellAccessoryCheckmark;
        BOOL danger=eq(key,@"remove")||eq(key,@"delete")||eq(key,@"logout");
        content.imageProperties.tintColor=danger?UIColor.systemRedColor:UIColor.systemBlueColor;
        if(danger)content.textProperties.color=UIColor.systemRedColor;
    }
    c.contentConfiguration=content;return c;
}
-(void)tableView:(UITableView*)table didSelectRowAtIndexPath:(NSIndexPath*)path{
    [table deselectRowAtIndexPath:path animated:YES];
    NSDictionary *row=[self item:path];NSString *key=row[@"action"];
    if(eq(key,@"lines"))return;
    if([key hasPrefix:@"theme:"]){[self.owner act:key];[self.tableView reloadData];return;}
    if(self.browser&&[row[@"selected"] boolValue]){if(!self.docked)[self close];return;}
    if(key.length)[self choose:key];
}
@end

@implementation AXDocument
-(void)viewDidLoad{
    [super viewDidLoad];self.view.backgroundColor=UIColor.systemBackgroundColor;
    self.area=[UITextView new];plainInput(self.area);self.area.font=mono(15);self.area.editable=self.input;
    self.area.textContainerInset=UIEdgeInsetsMake(18,14,24,14);self.area.text=self.body;pin(self.area,self.view);
    self.navigationItem.leftBarButtonItem=word(self.input?@"取消":@"完成",self,@selector(close));
    if(self.input)self.navigationItem.rightBarButtonItem=word(@"保存并运行",self,@selector(apply));
}
-(void)viewDidAppear:(BOOL)animated{[super viewDidAppear:animated];if(self.input)[self.area becomeFirstResponder];}
-(void)close{[self dismissViewControllerAnimated:YES completion:nil];}
-(void)apply{
    NSString *text=self.area.text;AXEditor *e=self.owner;
    [self dismissViewControllerAnimated:YES completion:^{[e send:@{@"action":@"applyInput",@"text":text}];}];
}
@end

@implementation AXGutter
-(void)drawRect:(CGRect)rect{
    UITextView *t=self.editor;
    if(!t||!self.starts.count||t.markedTextRange)return;
    NSString *s=t.text;NSLayoutManager *lm=t.layoutManager;
    if(!s.length||t.textStorage.length!=s.length)return;
    CGFloat top=t.textContainerInset.top-t.contentOffset.y;
    // The glyph position tracks wrapped lines, emoji and the system text metrics.
    NSUInteger lo=0,hi=self.starts.count;
    while(lo<hi){
        NSUInteger mid=(lo+hi)/2,idx=[self.starts[mid] unsignedIntegerValue];
        if(idx>=s.length){hi=mid;continue;}
        NSUInteger glyph=[lm glyphIndexForCharacterAtIndex:idx];
        if(glyph>=lm.numberOfGlyphs){hi=mid;continue;}
        CGRect box=[lm lineFragmentRectForGlyphAtIndex:glyph effectiveRange:NULL];
        if(box.origin.y+top+box.size.height<0)lo=mid+1;else hi=mid;
    }
    for(NSUInteger i=lo;i<self.starts.count;i++){
        NSUInteger idx=[self.starts[i] unsignedIntegerValue];if(idx>s.length)break;
        CGRect box;
        if(idx==s.length)box=lm.extraLineFragmentRect;
        else{
            NSUInteger glyph=[lm glyphIndexForCharacterAtIndex:idx];if(glyph>=lm.numberOfGlyphs)continue;
            box=[lm lineFragmentRectForGlyphAtIndex:glyph effectiveRange:NULL];
        }
        CGFloat y=box.origin.y+top;if(y>rect.origin.y+rect.size.height)break;
        NSString *n=[NSString stringWithFormat:@"%lu",(unsigned long)i+1];
        NSDictionary *attrs=@{NSFontAttributeName:mono(MAX(10,t.font.pointSize-3)),NSForegroundColorAttributeName:i==self.current?UIColor.systemBlueColor:UIColor.secondaryLabelColor};
        [n drawAtPoint:(CGPoint){self.bounds.size.width-6-[n sizeWithAttributes:attrs].width,y+2} withAttributes:attrs];
    }
}
@end

@implementation AXCanvas
-(void)layoutSubviews{[super layoutSubviews];[self.owner arrange];}
@end
@implementation AXEditor
-(void)viewDidLoad{
    [super viewDidLoad];
    self.title=@"AecsionX";self.compact=YES;self.collapsed=[NSUserDefaults.standardUserDefaults boolForKey:@"AXHideSidebar"];self.fraction=.40;self.mode=@"";
    self.view.backgroundColor=UIColor.systemBackgroundColor;
    self.canvas=[AXCanvas new];self.canvas.owner=self;self.canvas.clipsToBounds=YES;pin(self.canvas,self.view);
    self.runtime=[AXPreview new];
    self.runtime.backgroundColor=UIColor.systemBackgroundColor;self.runtime.keyboardDismissMode=UIScrollViewKeyboardDismissModeInteractive;
    self.runtime.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    __weak AXEditor *previewOwner=self;
    self.runtime.event=^(NSString *key,id value){[previewOwner send:@{@"action":@"event",@"key":key,@"value":value?:@""}];};
    [self.canvas addSubview:self.runtime];
#if __has_include(<UIKit/UIKit.h>)
    Class host=NSClassFromString(@"AXSwiftHost");
    if(host&&!self.safeMode){self.swiftHost=[host new];[self addChildViewController:self.swiftHost];[self.canvas addSubview:self.swiftHost.view];[self.swiftHost didMoveToParentViewController:self];}
#endif
    self.issue=[UILabel new];self.issue.hidden=YES;self.issue.textColor=UIColor.systemRedColor;self.issue.numberOfLines=3;
    self.issue.font=[UIFont systemFontOfSize:13 weight:.2];self.issue.backgroundColor=UIColor.secondarySystemBackgroundColor;
    [self.canvas addSubview:self.issue];
    self.side=[[AXList alloc] initWithStyle:UITableViewStylePlain];self.side.owner=self;self.side.docked=YES;self.side.browser=YES;
    [self addChildViewController:self.side];[self.canvas addSubview:self.side.view];[self.side didMoveToParentViewController:self];
    self.hairline=[UIView new];self.hairline.backgroundColor=UIColor.separatorColor;[self.canvas addSubview:self.hairline];
    self.gutter=[AXGutter new];self.gutter.backgroundColor=UIColor.systemBackgroundColor;[self.canvas addSubview:self.gutter];
    self.code=[UITextView new];plainInput(self.code);self.code.font=mono(16);self.code.delegate=self;
    self.code.textContainerInset=UIEdgeInsetsMake(20,5,34,16);self.code.editable=NO;
    self.code.accessibilityLabel=@"源代码";self.gutter.editor=self.code;[self.canvas addSubview:self.code];
    self.output=[UITextView new];plainInput(self.output);self.output.editable=NO;self.output.font=mono(14);
    self.output.textContainerInset=UIEdgeInsetsMake(14,10,22,10);[self.canvas addSubview:self.output];
    self.divider=[UIView new];self.divider.backgroundColor=UIColor.secondarySystemBackgroundColor;
    self.grip=[UIView new];self.grip.backgroundColor=UIColor.tertiaryLabelColor;[self.divider addSubview:self.grip];
    [self.divider addGestureRecognizer:[[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(drag:)]];
    [self.canvas addSubview:self.divider];
    self.panelBar=[UIToolbar new];self.panelLabel=[UILabel new];self.panelLabel.font=[UIFont systemFontOfSize:13 weight:.3];
    [self.canvas addSubview:self.panelBar];
    self.notice=[UILabel new];self.notice.backgroundColor=UIColor.secondarySystemBackgroundColor;
    self.notice.textColor=UIColor.labelColor;self.notice.font=[UIFont systemFontOfSize:14 weight:.2];self.notice.textAlignment=1;
    self.notice.numberOfLines=4;self.notice.hidden=YES;[self.canvas addSubview:self.notice];
    self.tokens=[NSRegularExpression regularExpressionWithPattern:@"(//[^\\n]*|/\\*[\\s\\S]*?\\*/|#[^\\n]*)|(\"(?:[^\"\\\\\\n]|\\\\.)*\"|'(?:[^'\\\\\\n]|\\\\.)*')|\\b(func|var|let|class|import|return|if|else|for|while|in|guard|switch|case|self|enum|protocol|public|private|struct|some|true|false|nil|async|await|try|def|print|from|or|and|not|as|void|int|float|double|char|const|using|function|new|SELECT|FROM|WHERE|CREATE|TABLE|INSERT|INTO|VALUES|local|then|end)\\b|(\\b\\d+(?:\\.\\d+)?\\b)|(@?\\b[A-Z]\\w*\\b|</?[A-Za-z][\\w-]*)" options:0 error:NULL];
    self.notice.layer.cornerRadius=14;self.notice.clipsToBounds=YES;
    self.grip.layer.cornerRadius=1.5;
    self.captionItem=[[UIBarButtonItem alloc] initWithCustomView:self.panelLabel];
    [self toolbar];[self layoutPanel];if(!self.safeMode)[self accessory];
}
-(NSArray*)keyCommands{
    return @[[UIKeyCommand keyCommandWithInput:@"r" modifierFlags:UIKeyModifierCommand action:@selector(run)],
      [UIKeyCommand keyCommandWithInput:@"r" modifierFlags:UIKeyModifierCommand|UIKeyModifierShift action:@selector(build)],
      [UIKeyCommand keyCommandWithInput:@"n" modifierFlags:UIKeyModifierCommand action:@selector(createProject)],
      [UIKeyCommand keyCommandWithInput:@"1" modifierFlags:UIKeyModifierCommand action:@selector(toggleSide)],
      [UIKeyCommand keyCommandWithInput:@"f" modifierFlags:UIKeyModifierCommand action:@selector(find)]];
}
-(void)accessory{
    UIToolbar *t=[[UIToolbar alloc] initWithFrame:CGRectMake(0,0,360,44)];
    NSMutableArray *keys=[NSMutableArray array];
    [keys addObject:symbol(@"arrow.uturn.backward",@"撤销",self,@selector(undoEdit))];
    if(!self.compact)[keys addObject:symbol(@"arrow.uturn.forward",@"重做",self,@selector(redoEdit))];
    NSArray *labels=self.compact?@[@"⇥",@"{",@"}"]:@[@"⇥",@"{",@"}",@"(",@")"];
    for(NSUInteger i=0;i<labels.count;i++){UIBarButtonItem *b=word(labels[i],self,@selector(insert:));b.tag=i;[keys addObject:b];}
    [keys addObject:space()];[keys addObject:symbol(@"keyboard.chevron.compact.down",@"收起键盘",self,@selector(done))];t.items=keys;self.code.inputAccessoryView=t;
}
-(void)insert:(UIBarButtonItem*)b{[self.code insertText:b.tag?b.title:@"    "];}
-(void)done{[self.view endEditing:YES];}
-(void)undoEdit{[self.code.undoManager undo];}
-(void)redoEdit{[self.code.undoManager redo];}
-(void)find{if([self.code respondsToSelector:@selector(findInteraction)])[self.code.findInteraction presentFindNavigatorShowingReplace:NO];}
-(UIAction*)command:(NSString*)key title:(NSString*)title icon:(NSString*)icon{
    __weak AXEditor *weak=self;
    UIAction *action=[UIAction actionWithTitle:title image:[UIImage systemImageNamed:icon] identifier:nil handler:^(UIAction *sender){
        AXEditor *editor=weak;
        if(eq(key,@"find"))[editor find];
        else if(eq(key,@"position"))[editor message:editor.cursorLabel?:@"第 1 行，第 1 列"];
        else [editor act:key];
    }];
    if(eq(key,@"delete"))action.attributes=UIMenuElementAttributesDestructive;
    if(eq(key,@"auto")&&[self.model[@"automatic"] boolValue])action.state=UIMenuElementStateOn;
    return action;
}
-(UIMenu*)moreMenu{
    NSString *kind=self.model[@"kind"];
    BOOL swift=eq(kind,@"swift"),web=eq(kind,@"html");
    NSMutableArray *menu=[NSMutableArray array],*file=[NSMutableArray array],*run=[NSMutableArray array];
    if(self.compact){
        [menu addObject:AXMenu(@"",nil,@[[self command:@"find" title:@"查找" icon:@"magnifyingglass"],
                                         [self command:@"assistant" title:@"AI 编程" icon:@"sparkles"]])];
    }
    [file addObject:[self command:@"add" title:@"新建文件" icon:@"doc.badge.plus"]];
    [file addObject:[self command:@"import" title:@"导入文件或项目" icon:@"square.and.arrow.down"]];
    [file addObject:[self command:@"copy" title:@"复制全部代码" icon:@"doc.on.doc"]];
    [file addObject:[self command:@"position" title:@"查看光标位置" icon:@"text.cursor"]];
    if(!eq(self.model[@"file"],@"index.html")){
        [file addObject:[self command:@"rename" title:@"重命名" icon:@"pencil"]];
        NSArray *rows=self.model[@"rows"];
        if(rows.count>1)[file addObject:[self command:@"delete" title:@"删除文件" icon:@"trash"]];
    }
    [menu addObject:AXMenu(@"文件",@"doc",file)];
    [menu addObject:[self command:@"project" title:@"项目设置与导出" icon:@"folder"]];
    if(swift){
        [run addObject:[self command:@"auto" title:@"自动刷新" icon:@"arrow.triangle.2.circlepath"]];
        [run addObject:[self command:@"report" title:@"预览日志" icon:@"text.alignleft"]];
    }else if(!web&&!eq(kind,@"sql"))[run addObject:[self command:@"stdin" title:@"程序输入" icon:@"keyboard"]];
    [run addObject:[self command:@"tools" title:@"构建" icon:@"hammer"]];
    [menu addObject:AXMenu(@"",nil,run)];
    [menu addObject:[self command:@"settings" title:@"设置" icon:@"gearshape"]];
    return AXMenu(@"",nil,menu);
}
-(void)toolbar{
    BOOL web=eq(self.model[@"kind"],@"html");
    UIBarButtonItem *play=symbol(self.running?@"stop.fill":web?@"square.and.arrow.up":@"play.fill",self.running?@"停止":web?@"导出网页 ZIP":@"运行",self,@selector(run));
    play.tintColor=self.running?UIColor.systemRedColor:UIColor.systemBlueColor;
    UIBarButtonItem *more=[[UIBarButtonItem alloc] initWithImage:[UIImage systemImageNamed:@"ellipsis.circle"] menu:[self moreMenu]];
    more.accessibilityLabel=@"更多";
    UIBarButtonItem *files=symbol(@"sidebar.left",@"项目与文件",self,@selector(toggleSide));
    self.navigationItem.leftBarButtonItems=self.compact?@[files]:@[files,symbol(@"magnifyingglass",@"查找",self,@selector(find))];
    self.navigationItem.rightBarButtonItems=self.compact?@[play,more]:@[play,symbol(@"sparkles",@"AI 编程",self,@selector(chatNow)),more];
}

-(void)layoutPanel{
    BOOL web=eq(self.mode,@"preview"),build=eq(self.mode,@"build");
    self.panelLabel.frame=CGRectMake(0,0,94,30);
    UIBarButtonItem *context=web?symbol(@"text.alignleft",@"预览日志",self,@selector(report)):build?symbol(@"clock",@"构建操作",self,@selector(tools)):symbol(@"keyboard",@"输入",self,@selector(stdinAction));
    if(eq(self.model[@"kind"],@"sql")&&!build)context=symbol(@"arrow.clockwise",@"重跑",self,@selector(run));
    self.panelBar.items=@[self.captionItem,space(),context,symbol(self.expanded?@"arrow.down.right.and.arrow.up.left":@"arrow.up.left.and.arrow.down.right",@"切换全屏",self,@selector(zoom)),symbol(@"xmark",@"关闭",self,@selector(closePane))];
}
-(void)arrange{
    CGFloat w=self.canvas.bounds.size.width,h=self.canvas.bounds.size.height;
    if(w<1||h<1)return;
    if(self.compact!=(w<600)){self.compact=w<600;[self toolbar];if(!self.safeMode)[self accessory];}
    BOOL has=self.mode.length>0,full=has&&self.expanded;
    CGFloat left=w>=810&&!self.collapsed&&!full?MIN(292,MAX(246,w*.228)):0;
    self.side.view.hidden=left==0;if(left)self.side.view.frame=CGRectMake(0,0,left,h);
    self.hairline.hidden=!left;self.hairline.frame=CGRectMake(left-.5,0,0.5,h);
    CGFloat avail=w-left;
    BOOL col=avail<620||(h>avail*1.16&&avail<810);self.stacked=col;
    BOOL small=col&&h<400&&self.code.isFirstResponder&&!full;
    BOOL visible=has&&!small;
    CGFloat gap=visible&&!full?15:0;
    CGFloat pw=full?avail:!visible?0:col?avail:MIN(avail-333,MAX(280,avail*self.fraction));
    CGFloat ph=full?h:!visible?0:col?MIN(h-125,MAX(108,h*self.fraction)):h;
    ph=MAX(0,ph);
    CGFloat ew=full?0:avail-(col?0:pw+gap),eh=full?0:h-(col?ph+gap:0);
    BOOL numbers=!self.safeMode&&[self.model[@"lines"] boolValue];
    CGFloat digits=self.gutter.starts.count>9999?5:self.gutter.starts.count>999?4:3;
    CGFloat gutter=numbers?MAX(40,(self.code.font.pointSize-3)*digits*.62+16):0;
    self.code.hidden=full;self.gutter.hidden=full||!numbers;
    self.gutter.frame=CGRectMake(left,0,gutter,MAX(0,eh));
    self.code.frame=CGRectMake(left+gutter,0,MAX(0,ew-gutter),MAX(0,eh));
    self.divider.hidden=gap==0;
    self.divider.frame=col?CGRectMake(left,eh,avail,gap):CGRectMake(left+ew,0,gap,h);
    self.grip.frame=col?CGRectMake(avail/2-18,6,36,3):CGRectMake(6,h/2-18,3,36);
    CGFloat x=w-pw,y=h-ph,head=MIN(44,ph);
    self.panelBar.hidden=!visible;self.panelBar.frame=CGRectMake(x,y,pw,head);
    CGRect body=CGRectMake(x,y+head,pw,MAX(0,ph-head));
    BOOL web=visible&&eq(self.mode,@"preview");
    self.output.hidden=!visible||web;self.output.frame=body;
    self.runtime.hidden=!web||self.swiftHost!=nil;
    self.runtime.frame=body;
    self.swiftHost.view.hidden=!web;self.swiftHost.view.frame=body;
    self.issue.hidden=!web||!self.issue.text.length;
    self.issue.frame=CGRectMake(x+4,y+head,MAX(0,pw-8),MIN(62,body.size.height));
    CGFloat noticeW=MIN(460,MAX(1,avail-24));
    CGSize noticeSize=[self.notice sizeThatFits:(CGSize){MAX(1,noticeW-32),92}];
    CGFloat nw=MIN(noticeW,noticeSize.width+32),nh=MIN(100,noticeSize.height+24);
    self.notice.frame=CGRectMake(left+(avail-nw)/2,MAX(0,h-nh-18),nw,nh);
    [self.gutter setNeedsDisplay];
}
-(void)viewDidLayoutSubviews{
    [super viewDidLayoutSubviews];
    // UITextView handles caret visibility while the keyboard changes size.
}
-(void)drag:(UIPanGestureRecognizer*)g{
    if(g.state==UIGestureRecognizerStateBegan)self.initialFraction=self.fraction;
    CGPoint p=[g translationInView:self.canvas];
    CGFloat delta=self.stacked?p.y/MAX(1,self.canvas.bounds.size.height):p.x/MAX(1,self.canvas.bounds.size.width-(self.side.view.hidden?0:self.side.view.frame.size.width));
    self.fraction=MAX(.22,MIN(.72,self.initialFraction-delta));[self.canvas setNeedsLayout];
}
-(void)transition{
    [self.canvas setNeedsLayout];
    [UIView animateWithDuration:0.22 animations:^{[self.canvas layoutIfNeeded];}];
}
-(void)toggleSide{
    if(self.canvas.bounds.size.width<810||self.expanded){[self files];return;}
    self.collapsed=!self.collapsed;[NSUserDefaults.standardUserDefaults setBool:self.collapsed forKey:@"AXHideSidebar"];[self transition];
}
-(void)zoom{[self done];self.expanded=!self.expanded;[self layoutPanel];[self transition];}
-(void)closePane{[self act:@"closePanel"];}
-(void)files{[self act:@"side"];}
-(void)createProject{[self act:@"new"];}
-(void)chatNow{[self act:@"assistant"];}
-(void)tools{[self act:@"tools"];}
-(void)report{[self act:@"report"];}
-(void)stdinAction{[self act:@"stdin"];}
-(void)build{if(eq(self.model[@"kind"],@"swift")||eq(self.model[@"kind"],@"html"))[self act:@"build"];else [self message:@"只有 SwiftUI 和网页项目支持打包 IPA。"];}
-(void)run{if(self.stacked||self.canvas.bounds.size.width<620)[self done];[self act:self.running?@"stop":eq(self.model[@"kind"],@"html")?@"webZip":@"run"];}
-(void)send:(NSDictionary*)data{
    [self.engine[@"ax"] callWithArguments:@[data]];
    if(self.engine.exception)[self message:self.engine.exception.toString];

}
-(void)act:(NSString*)a{if(self.model)[self send:@{@"action":a}];}
-(void)message:(NSString*)s{
    self.notice.text=s;self.notice.hidden=NO;[self.canvas setNeedsLayout];
    [NSObject cancelPreviousPerformRequestsWithTarget:self selector:@selector(hideNotice) object:nil];
    [self performSelector:@selector(hideNotice) withObject:nil afterDelay:4.0];
}
-(void)hideNotice{self.notice.hidden=YES;}
-(void)paint{
    if(self.safeMode)return;
    UITextView *t=self.code;if(t.markedTextRange||self.changing)return;
    NSString *s=t.text;self.changing=YES;
    NSMutableArray *indices=[NSMutableArray array];[indices addObject:@0];
    for(NSUInteger i=0;i<s.length;i++)if([s characterAtIndex:i]=='\n')[indices addObject:@(i+1)];
    self.gutter.starts=indices;[self.canvas setNeedsLayout];
    if(s.length&&s.length<125000&&s.length==t.textStorage.length){
        NSRange all=NSMakeRange(0,s.length);NSTextStorage *storage=t.textStorage;
        [storage beginEditing];[storage addAttribute:NSForegroundColorAttributeName value:UIColor.labelColor range:all];
        NSArray *colors=@[UIColor.secondaryLabelColor,UIColor.systemRedColor,UIColor.systemIndigoColor,UIColor.systemBlueColor,UIColor.systemIndigoColor];
        NSArray *matches=[self.tokens matchesInString:s options:0 range:all];
        for(NSUInteger i=0;i<matches.count;i++){
            NSTextCheckingResult *match=matches[i];
            for(NSUInteger j=0;j<colors.count;j++)if([match rangeAtIndex:j+1].length){
                [storage addAttribute:NSForegroundColorAttributeName value:colors[j] range:match.range];break;
            }
        }
        [storage endEditing];
    }
    self.changing=NO;[self cursor];
}
-(void)cursor{
    NSUInteger idx=self.code.selectedRange.location;
    if(idx>self.code.text.length||!self.gutter.starts.count)return;
    NSUInteger l=0,r=self.gutter.starts.count;
    while(l+1<r){NSUInteger m=(l+r)/2;if([self.gutter.starts[m] unsignedIntegerValue]<=idx)l=m;else r=m;}
    self.gutter.current=l;[self.gutter setNeedsDisplay];
    self.cursorLabel=[NSString stringWithFormat:@"第 %lu 行，第 %lu 列",(unsigned long)(l+1),(unsigned long)(1+idx-[self.gutter.starts[l] unsignedIntegerValue])];
}
-(void)scrollViewDidScroll:(UIScrollView*)v{[self.gutter setNeedsDisplay];}
-(void)textViewDidChangeSelection:(UITextView*)v{if(!self.changing)[self cursor];}
-(void)textViewDidBeginEditing:(UITextView*)v{[self.canvas setNeedsLayout];}
-(void)textViewDidEndEditing:(UITextView*)v{[self.canvas setNeedsLayout];}
-(void)textViewDidChange:(UITextView*)v{
    if(self.changing||!self.model)return;
    [self send:@{@"action":@"edit",@"file":self.model[@"file"],@"id":self.model[@"id"],@"text":v.text?:@""}];
    [NSObject cancelPreviousPerformRequestsWithTarget:self selector:@selector(paint) object:nil];
    [self performSelector:@selector(paint) withObject:nil afterDelay:.08];
}
-(BOOL)textView:(UITextView*)v shouldChangeTextInRange:(NSRange)r replacementText:(NSString*)text{
    if(!eq(text,@"\n")||v.markedTextRange||r.location>v.text.length)return YES;
    NSString *s=v.text;NSUInteger a=r.location,b;
    while(a&&[s characterAtIndex:a-1]!='\n')a--;
    b=a;while(b<r.location&&([s characterAtIndex:b]==' '||[s characterAtIndex:b]=='\t'))b++;
    NSString *indent=[s substringWithRange:NSMakeRange(a,b-a)];
    if(r.location&&[s characterAtIndex:r.location-1]=='{')indent=[indent stringByAppendingString:@"    "];
    if(!indent.length)return YES;
    [v insertText:[@"\n" stringByAppendingString:indent]];return NO;
}


-(void)ask:(NSDictionary*)d{
    NSString *action=d[@"action"];BOOL danger=[d[@"danger"] boolValue];
    UIAlertController *a=[UIAlertController alertControllerWithTitle:d[@"title"] message:d[@"text"] preferredStyle:UIAlertControllerStyleAlert];
    NSArray *fields=d[@"fields"];
    for(NSUInteger i=0;i<fields.count;i++){
        NSArray *field=fields[i];
        [a addTextFieldWithConfigurationHandler:^(UITextField *t){
            t.placeholder=field[0];t.text=field[1];t.autocorrectionType=UITextAutocorrectionTypeNo;t.autocapitalizationType=UITextAutocapitalizationTypeNone;
        }];
    }
    __weak AXEditor *owner=self;__weak UIAlertController *dialog=a;
    if(eq(action,@"verify"))self.authDialog=a;
    [a addAction:[UIAlertAction actionWithTitle:@"取消" style:UIAlertActionStyleCancel handler:^(UIAlertAction *x){if(eq(action,@"verify"))[owner act:@"cancelAuth"];}]];
    NSString *ok=danger?@"删除":eq(action,@"submit")?@"上传并编译":eq(action,@"verify")?@"复制并打开 GitHub":@"确定";
    [a addAction:[UIAlertAction actionWithTitle:ok style:danger?UIAlertActionStyleDestructive:UIAlertActionStyleDefault handler:^(UIAlertAction *x){
        NSMutableArray *values=[NSMutableArray array];NSArray *inputs=dialog.textFields;
        for(NSUInteger i=0;i<inputs.count;i++)[values addObject:[(UITextField*)inputs[i] text]?:@""];
        [owner send:@{@"action":action,@"values":values}];
    }]];
    [self presentViewController:a animated:YES completion:nil];
}
-(void)documentPicker:(UIDocumentPickerViewController*)vc didPickDocumentsAtURLs:(NSArray*)urls{
    NSURL *u=urls.firstObject;if(!u)return;
    BOOL scoped=[u startAccessingSecurityScopedResource];
    NSData *bytes=[NSData dataWithContentsOfURL:u];
    if(scoped)[u stopAccessingSecurityScopedResource];
    if(!bytes||bytes.length>900000){[self message:@"请选择 900 KB 以内的代码或项目文件"];return;}
    NSString *text=[[NSString alloc] initWithData:bytes encoding:NSUTF8StringEncoding];
    if(!text){[self message:@"请选择 UTF-8 文本文件"];return;}
    [self send:@{@"action":@"loaded",@"text":text,@"name":u.lastPathComponent}];
}
-(void)deferredSheet:(NSDictionary*)d{
    if(!self.presentedViewController)[self receive:d];
}
-(void)receive:(NSDictionary*)d{
    NSString *type=d[@"type"];
    if(eq(type,@"chat")){
        if(self.presentedViewController)return;
        [self done];AXChat *c=[AXChat new];c.owner=self;self.chat=c;
        UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:c];
        nav.modalPresentationStyle=UIModalPresentationFormSheet;
        [self presentViewController:nav animated:YES completion:nil];return;
    }
    if(eq(type,@"chatState")){self.chat.data=d;[self.chat refresh];return;}
    if(eq(type,@"state")){
        self.model=d;self.title=d[@"file"];
        [self.side configureRows:d[@"rows"]];[self.side updateHeader];[self.side.tableView reloadData];
        self.view.window.overrideUserInterfaceStyle=eq(d[@"theme"],@"dark")?UIUserInterfaceStyleDark:eq(d[@"theme"],@"light")?UIUserInterfaceStyleLight:UIUserInterfaceStyleUnspecified;
        self.changing=YES;
        if(d[@"source"]){
            self.code.editable=YES;self.code.text=d[@"source"];
            self.code.selectedRange=NSMakeRange(0,0);self.code.contentOffset=(CGPoint){0,0};
            [self.code.undoManager removeAllActions];
        }
        self.code.font=mono([d[@"font"] doubleValue]);self.changing=NO;
        [self paint];[self toolbar];[self.canvas setNeedsLayout];return;
    }
    if(eq(type,@"panel")){
        BOOL changed=!eq(self.mode,d[@"kind"]),button=self.running!=[d[@"running"] boolValue];
        self.mode=d[@"kind"];self.running=[d[@"running"] boolValue];
        if(changed)self.expanded=NO;
        self.panelLabel.text=d[@"title"];self.panelLabel.accessibilityLabel=d[@"title"];
        self.issue.text=d[@"issue"]?:@"";
        if(eq(self.mode,@"preview")){
            NSDictionary *tree=d[@"tree"];
            if(tree){
#if __has_include(<UIKit/UIKit.h>)
                if(self.swiftHost)[(id<AXSwiftRendering>)self.swiftHost applyTree:tree animated:[d[@"animated"] boolValue] callback:self.runtime.event];
                else
#endif
                [self.runtime update:tree animate:[d[@"animated"] boolValue]];
            }
            [self.canvas setNeedsLayout];
        }else{
            self.output.text=d[@"text"];if(self.output.text.length)[self.output scrollRangeToVisible:NSMakeRange(self.output.text.length,0)];
        }
        if(button)[self toolbar];
        if(changed){[self layoutPanel];[self transition];}
        return;
    }
    if(eq(type,@"closeAuth")){[self.authDialog dismissViewControllerAnimated:YES completion:nil];return;}
    if(eq(type,@"notice")){[self message:d[@"text"]];return;}
    if(self.presentedViewController){
        if([self.presentedViewController isKindOfClass:[UIAlertController class]]){
            [self performSelector:@selector(deferredSheet:) withObject:d afterDelay:0.45];
        }else [self message:@"请先关闭当前面板"];
        return;
    }
    [self done];
    if(eq(type,@"ask")){[self ask:d];return;}
    if(eq(type,@"import")){
        UIDocumentPickerViewController *p=[[UIDocumentPickerViewController alloc] initWithDocumentTypes:@[@"public.data"] inMode:UIDocumentPickerModeImport];
        p.delegate=self;[self presentViewController:p animated:YES completion:nil];return;
    }
    UIViewController *target=nil;
    if(eq(type,@"list")){
        BOOL browser=[d[@"browser"] boolValue];
        AXList *vc=[[AXList alloc] initWithStyle:browser?UITableViewStylePlain:UITableViewStyleInsetGrouped];
        vc.owner=self;vc.browser=browser;[vc configureRows:d[@"rows"]];target=vc;
    }else if(eq(type,@"read")||eq(type,@"input")){
        AXDocument *vc=[AXDocument new];vc.owner=self;vc.input=eq(type,@"input");vc.body=d[@"text"];target=vc;
    }
    if(target){
        target.title=d[@"title"];UINavigationController *nav=[[UINavigationController alloc] initWithRootViewController:target];
        nav.modalPresentationStyle=UIModalPresentationFormSheet;[self presentViewController:nav animated:YES completion:nil];
    }
}
@end

