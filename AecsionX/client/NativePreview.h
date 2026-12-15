// Standalone arm64 build: render the interpreted view tree with native controls.
static CGFloat AXLimit(id val,CGFloat fallback,CGFloat min,CGFloat max){
 if(![val isKindOfClass:[NSNumber class]])return fallback;
 double d=[val doubleValue];return d>=min&&d<=max?d:fallback;
}
static NSString *AXString(id value){return [value isKindOfClass:[NSString class]]?value:@"";}
static UIColor *AXColor(id k){
 if(![k isKindOfClass:[NSString class]])return nil;
 return (@{@"blue":UIColor.systemBlueColor,@"indigo":UIColor.systemIndigoColor,@"green":UIColor.systemGreenColor,@"red":UIColor.systemRedColor,@"orange":UIColor.systemOrangeColor,@"purple":UIColor.systemPurpleColor,@"pink":UIColor.systemPinkColor,@"gray":UIColor.systemGrayColor,@"yellow":UIColor.systemYellowColor,@"mint":UIColor.systemMintColor,@"teal":UIColor.systemTealColor,@"cyan":UIColor.systemTealColor,@"white":UIColor.whiteColor,@"black":UIColor.blackColor,@"primary":UIColor.labelColor,@"secondary":UIColor.secondaryLabelColor})[k];
}
@interface AXPreview:UIScrollView
@property(copy) void(^event)(NSString*,id);
@property(strong) NSDictionary *tree;
@property(strong) NSMutableDictionary *cache,*used,*events;
@property BOOL rendering;
@property CGSize last;
-(void)update:(NSDictionary*)tree animate:(BOOL)animate;
@end
@implementation AXPreview
-(void)changed:(UIControl*)control{
 NSDictionary *m=self.events[@(control.tag)];if(!m||self.rendering)return;
 NSString *key=m[@"change"]?:m[@"tap"];id val=@"";
 if([control isKindOfClass:[UISegmentedControl class]])val=@([(UISegmentedControl*)control selectedSegmentIndex]);
 else if([control isKindOfClass:[UITextField class]]){
    UITextField *field=(UITextField*)control;if(field.markedTextRange)return;val=field.text?:@"";
 }else if([control isKindOfClass:[UISwitch class]])val=@([(UISwitch*)control isOn]);
 else if([control isKindOfClass:[UIStepper class]])val=@([(UIStepper*)control value]);
 else if([control isKindOfClass:[UISlider class]]){
    UISlider *sl=(UISlider*)control;double step=AXLimit(m[@"step"],0,.00001,1e6),d=sl.value;
    if(step>0)d=sl.minimumValue+(long long)((d-sl.minimumValue)/step+.5)*step;
    val=@(MIN(sl.maximumValue,d));
 }
 if(self.event&&key)self.event(key,val);
}
-(void)tapped:(UITapGestureRecognizer*)sender{NSString *key=self.events[@(sender.view.tag)][@"tap"];if(key&&self.event)self.event(key,@"");}
-(void)leave:(UITextField*)f{[f resignFirstResponder];}
-(UIView*)item:(NSDictionary*)n role:(NSString*)role make:(UIView*(^)(void))make{
 NSString *key=[NSString stringWithFormat:@"%@-%@-%@",n[@"path"],n[@"type"],role];
 UIView *v=self.cache[key];BOOL fresh=!v;
 if(!v){v=make();[self addSubview:v];}
 self.used[key]=v;
 if(eq(role,@"control")||eq(role,@"tap")){
    v.tag=(NSInteger)self.events.allKeys.count+1;self.events[@(v.tag)]=n;
    if(fresh&&eq(role,@"tap")){v.userInteractionEnabled=YES;[v addGestureRecognizer:[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(tapped:)]];}
 }
 return v;
}
-(CGFloat)drawNode:(NSDictionary*)n x:(CGFloat)x y:(CGFloat)y width:(CGFloat)w tint:(UIColor*)inherited size:(CGFloat)pt{
 NSString *t=n[@"type"],*text=AXString(n[@"text"]);
 NSArray *kids=n[@"children"];
 UIColor *color=AXColor(n[@"color"])?:inherited,*bg=AXColor(n[@"bg"]);
 CGFloat p=AXLimit(n[@"pad"],0,0,70);p=MIN(p,w*.3);
 CGFloat sw=AXLimit(n[@"w"],w,1,1500);
 if(sw<w){x+=(w-sw)/2;w=sw;}
 CGFloat origin=y,ox=x,ow=w,r=AXLimit(n[@"radius"],0,0,150);
 x+=p;y+=p;w=MAX(1,w-2*p);
 CGFloat size=AXLimit(n[@"size"],pt,6,90),spacing=AXLimit(n[@"spacing"],10,0,100);
 CGFloat h=0,desired=AXLimit(n[@"h"],0,1,1300);
 UIFont *font=[UIFont systemFontOfSize:size weight:[n[@"bold"] boolValue]?.38:0];
 BOOL shape=eq(t,@"Circle")||eq(t,@"Rectangle")||eq(t,@"Capsule")||eq(t,@"RoundedRectangle");
 BOOL action=eq(t,@"Button")||eq(t,@"NavigationLink")||eq(t,@"Link");
 BOOL pair=eq(t,@"Stepper")||eq(t,@"Toggle");
 BOOL field=eq(t,@"TextField")||eq(t,@"SecureField")||eq(t,@"TextEditor");
 BOOL picker=eq(t,@"Picker");BOOL input=pair||picker||field||eq(t,@"Slider");
 BOOL leaf=action||input||shape||eq(t,@"Text")||eq(t,@"Label")||eq(t,@"Image")||eq(t,@"ProgressView")||eq(t,@"Spacer")||eq(t,@"Divider");
 UIView *back=nil,*v=nil;
 if(bg&&!shape){back=[self item:n role:@"back" make:^UIView*{return [UIView new];}];back.backgroundColor=bg;back.layer.cornerRadius=r;}
 if(!leaf){
   if([n[@"heading"] length]||eq(t,@"Section")){
    UILabel *label=(UILabel*)[self item:n role:@"title" make:^UIView*{return [UILabel new];}];
    label.text=n[@"heading"]?:text;label.font=[UIFont systemFontOfSize:22 weight:.35];label.frame=CGRectMake(x,y,w,30);h=38;
   }
   BOOL row=eq(t,@"HStack")||eq(t,@"LazyHStack"),overlay=eq(t,@"ZStack");
   CGFloat unit=row&&kids.count?MAX(1,(w-(kids.count-1)*spacing)/kids.count):w;
   for(NSUInteger i=0;i<kids.count;i++){
      NSDictionary *child=kids[i];CGFloat cy=y+((row||overlay)?0:h);
      CGFloat height=[self drawNode:child x:x+(row?i*(unit+spacing):0) y:cy width:unit tint:color size:size];
      if(row||overlay)h=MAX(h,height);else h+=height+(i+1<kids.count?spacing:0);
   }
 }else if(eq(t,@"Spacer"))h=desired?:14;
 else if(shape||eq(t,@"Divider")){
    v=[self item:n role:@"shape" make:^UIView*{return [UIView new];}];BOOL div=eq(t,@"Divider");
    h=desired?desired:div?1:66;CGFloat width=eq(t,@"Circle")?MIN(w,h):w;
    v.frame=CGRectMake(x+(w-width)/2,y,width,h);v.backgroundColor=bg?:color?:(div?UIColor.separatorColor:UIColor.systemBlueColor);
    v.layer.cornerRadius=eq(t,@"Circle")||eq(t,@"Capsule")?MIN(h,width)/2:r;
 }else if(eq(t,@"Image")){
    UIImageView *iv=(UIImageView*)[self item:n role:@"image" make:^UIView*{return [UIImageView new];}];
    iv.contentMode=UIViewContentModeScaleAspectFit;iv.image=[UIImage systemImageNamed:AXString(n[@"icon"])]?:[UIImage systemImageNamed:@"photo"];
    iv.tintColor=color?:UIColor.labelColor;h=desired?:size*1.24;iv.frame=CGRectMake(x,y,w,h);v=iv;
 }else if(eq(t,@"ProgressView")){
    UIProgressView *pr=(UIProgressView*)[self item:n role:@"progress" make:^UIView*{return [UIProgressView new];}];
    pr.progress=AXLimit(n[@"value"],0,0,1);pr.tintColor=color?:UIColor.systemBlueColor;h=14;pr.frame=CGRectMake(x,y+5,w,4);v=pr;
 }else if(action){
    UIButton *b=(UIButton*)[self item:n role:@"control" make:^UIView*{
      UIButton *a=[UIButton buttonWithType:UIButtonTypeSystem];[a addTarget:self action:@selector(changed:) forControlEvents:UIControlEventTouchUpInside];return a;}];
    if(!text.length&&kids.count)text=AXString(kids[0][@"text"]);
    [b setTitle:text.length?text:@"按钮" forState:UIControlStateNormal];b.titleLabel.font=font;
    BOOL fill=eq(n[@"style"],@"borderedProminent");
    b.backgroundColor=fill?(color?:UIColor.systemBlueColor):eq(n[@"style"],@"bordered")?UIColor.secondarySystemBackgroundColor:nil;
    [b setTitleColor:fill?UIColor.whiteColor:color?:UIColor.systemBlueColor forState:UIControlStateNormal];
    b.enabled=![n[@"disabled"] boolValue];b.layer.cornerRadius=r?:10;
    h=desired?:42;b.frame=CGRectMake(x,y,w,h);v=b;
 }else if(input){
    UIControl *c=(UIControl*)[self item:n role:@"control" make:^UIView*{
      UIControl *a;
      if(field){
        UITextField *f=[UITextField new];f.borderStyle=UITextBorderStyleRoundedRect;f.secureTextEntry=eq(t,@"SecureField");
        [f addTarget:self action:@selector(leave:) forControlEvents:UIControlEventEditingDidEndOnExit];a=f;
      }else if(picker)a=[[UISegmentedControl alloc] initWithItems:n[@"choices"]];else if(eq(t,@"Toggle"))a=[UISwitch new];else if(eq(t,@"Stepper"))a=[UIStepper new];else a=[UISlider new];
      [a addTarget:self action:@selector(changed:) forControlEvents:field?UIControlEventEditingChanged:UIControlEventValueChanged];return a;}];
    c.enabled=![n[@"disabled"] boolValue];c.tintColor=color?:UIColor.systemBlueColor;
    h=desired?:42;CGFloat width=pair?MIN(w,eq(t,@"Toggle")?51:94):w;
    c.frame=CGRectMake(x+w-width,y+(pair?(h-32)/2:0),width,pair?32:h);
    if(pair){
      UILabel *lab=(UILabel*)[self item:n role:@"caption" make:^UIView*{return [UILabel new];}];
      lab.text=text;lab.font=font;lab.frame=CGRectMake(x,y,MAX(0,w-width-5),h);lab.textColor=color?:UIColor.labelColor;
    }
    double lo=AXLimit(n[@"min"],0,-1e7,1e7),hi=MAX(lo+.001,AXLimit(n[@"max"],1,-1e7,1e7)),val=AXLimit(n[@"value"],lo,lo,hi);
    if(field){
      UITextField *f=(UITextField*)c;f.placeholder=text;
      if(!f.markedTextRange&&![f.text isEqualToString:AXString(n[@"value"])])f.text=AXString(n[@"value"]);
    }else if(picker){
      UISegmentedControl *seg=(UISegmentedControl*)c;NSArray *opts=n[@"choices"];
      if(seg.numberOfSegments!=opts.count){
       [seg removeAllSegments];for(NSUInteger z=0;z<opts.count;z++)[seg insertSegmentWithTitle:opts[z] atIndex:z animated:NO];
      }else for(NSUInteger z=0;z<opts.count;z++)[seg setTitle:opts[z] forSegmentAtIndex:z];
      NSInteger idx=[n[@"value"] integerValue];seg.selectedSegmentIndex=idx>=0&&(NSUInteger)idx<opts.count?idx:-1;
    }else if(eq(t,@"Toggle"))[(UISwitch*)c setOn:AXLimit(n[@"value"],0,0,1)>0];
    else if(eq(t,@"Stepper")){
     UIStepper *st=(UIStepper*)c;st.maximumValue=MAX(hi,st.minimumValue+1);st.minimumValue=lo;st.maximumValue=hi;st.stepValue=AXLimit(n[@"step"],1,.00001,1e6);st.value=val;
    }else{
     UISlider *sl=(UISlider*)c;sl.minimumValue=lo;sl.maximumValue=hi;sl.value=val;
    }
    v=c;
 }else{
    UILabel *l=(UILabel*)[self item:n role:@"text" make:^UIView*{return [UILabel new];}];
    l.text=eq(t,@"Label")?[NSString stringWithFormat:@"•  %@",text]:text;l.textColor=color?:UIColor.labelColor;l.font=font;l.numberOfLines=0;
    l.textAlignment=eq(n[@"align"],@"leading")?0:eq(n[@"align"],@"trailing")?2:1;
    h=desired?:MAX(size*1.24,([l sizeThatFits:(CGSize){w,5000}].height+2));
    l.frame=CGRectMake(x,y,w,h);v=l;
 }
 h=MAX(h,desired)+p*2;
 CGFloat alpha=AXLimit(n[@"opacity"],1,0,1);v.alpha=alpha;back.alpha=alpha;
 if(back)back.frame=CGRectMake(ox,origin,ow,h);
 if(!action&&n[@"tap"]){
   UIView *hit=[self item:n role:@"tap" make:^UIView*{return [UIView new];}];hit.frame=CGRectMake(ox,origin,ow,h);
 }
 return h;
}
-(void)reflow{
 if(self.rendering||!self.tree||self.bounds.size.width<2)return;
 self.rendering=YES;self.last=self.bounds.size;self.used=[NSMutableDictionary dictionary];self.events=[NSMutableDictionary dictionary];
 CGFloat w=MAX(1,self.bounds.size.width-24),h=[self drawNode:self.tree x:12 y:18 width:w tint:nil size:17];
 NSArray *keys=self.cache.allKeys;for(NSUInteger i=0;i<keys.count;i++){if(!self.used[keys[i]])[self.cache[keys[i]] removeFromSuperview];}
 self.cache=self.used;self.contentSize=(CGSize){self.bounds.size.width,h+40};self.rendering=NO;
}
-(void)layoutSubviews{[super layoutSubviews];if(self.last.width!=self.bounds.size.width||self.last.height!=self.bounds.size.height)[self reflow];}
-(void)update:(NSDictionary*)tree animate:(BOOL)animate{
 self.tree=tree;
 if(animate)[UIView animateWithDuration:.23 animations:^{[self reflow];}];else [self reflow];
}
@end
