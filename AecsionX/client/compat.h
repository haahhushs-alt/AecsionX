// ABI declarations used only by the Linux cross-build. Xcode uses the SDK above.
#define nil ((id)0)
#define NULL ((void*)0)
#define NO 0
typedef _Bool BOOL;
typedef long NSInteger;
typedef unsigned long NSUInteger;
typedef double CGFloat; typedef struct {double x,y;} CGPoint; typedef struct {double width,height;} CGSize; typedef struct {CGPoint origin; CGSize size;} CGRect;

enum {UIUserInterfaceStyleDark=2,UIScrollViewContentInsetAdjustmentNever=2,NSUTF8StringEncoding=4,NSURLRequestReloadIgnoringLocalCacheData=1};
@class NSData, NSString, NSError, NSURLSession, UISceneSession, UISceneConnectionOptions;
@interface NSObject
+(instancetype)new;
+(instancetype)alloc;
+(Class)class;
-(BOOL)respondsToSelector:(SEL)selector;
-(BOOL)isKindOfClass:(Class)c;
@end
@interface NSString:NSObject
-(BOOL)isEqualToString:(NSString*)s;
-(BOOL)hasPrefix:(NSString*)s;
-(NSString*)stringByAppendingString:(NSString*)s;
-(instancetype)initWithData:(NSData*)data encoding:(NSUInteger)n;
@end
@interface NSNumber:NSObject
+(instancetype)numberWithInteger:(NSInteger)n;
+(instancetype)numberWithLong:(long)n;
@end
@interface NSDictionary:NSObject
+(instancetype)dictionaryWithObjects:(const id[])a forKeys:(const id[])keys count:(NSUInteger)n;
-(id)objectForKeyedSubscript:(id)key;
@end
@interface NSURL:NSObject
+(instancetype)URLWithString:(NSString*)s;
@property(readonly) NSString *path,*scheme,*host;
@property(readonly) BOOL isFileURL;
@end
@interface NSURLRequest:NSObject
@property(readonly) NSURL *URL;
@end
@interface NSMutableURLRequest:NSURLRequest
+(instancetype)requestWithURL:(NSURL*)u;
@property double timeoutInterval;
@property NSUInteger cachePolicy;
@property(copy) NSData *HTTPBody;
@property(copy) NSString *HTTPMethod;
-(void)setValue:(NSString*)v forHTTPHeaderField:(NSString*)f;
@end
@interface NSBundle:NSObject
+(instancetype)mainBundle;
-(NSURL*)URLForResource:(NSString*)s withExtension:(NSString*)e;
@end
@interface NSError:NSObject
@property(readonly) NSString *localizedDescription;
@end
@interface NSJSONSerialization:NSObject
+(NSData*)dataWithJSONObject:(id)obj options:(NSUInteger)opt error:(NSError**)err;
@end
@interface NSURLResponse:NSObject @end
@interface NSHTTPURLResponse:NSURLResponse
-(NSInteger)statusCode;
@end
@interface NSURLSessionConfiguration:NSObject
+(instancetype)ephemeralSessionConfiguration;
@end
@interface NSURLSessionDataTask:NSObject
-(void)resume;
@end
@interface NSURLSession:NSObject
+(instancetype)sessionWithConfiguration:(NSURLSessionConfiguration*)config;
-(NSURLSessionDataTask*)dataTaskWithRequest:(NSURLRequest*)req completionHandler:(void(^)(NSData*,NSURLResponse*,NSError*))block;
-(void)finishTasksAndInvalidate;
@end
@interface NSOperationQueue:NSObject
+(instancetype)mainQueue;
-(void)addOperationWithBlock:(void(^)(void))block;
@end
@protocol UIApplicationDelegate @end
@protocol UIWindowSceneDelegate @end
@interface UIResponder:NSObject @end
@interface UIScene:UIResponder @end
@interface UIWindowScene:UIScene @end
@interface UIView:UIResponder
@property CGRect bounds;
@property NSInteger overrideUserInterfaceStyle;
@end
@interface UIViewController:UIResponder
@property(strong) UIView *view;
@end
@interface UIWindow:UIView
-(instancetype)initWithWindowScene:(UIWindowScene*)s;
@property(strong) UIViewController *rootViewController;
-(void)makeKeyAndVisible;
@end
@interface UIScrollView:UIView
@property NSInteger contentInsetAdjustmentBehavior;
@property BOOL bounces;
@end
@interface UIApplication:UIResponder
+(instancetype)sharedApplication;
-(void)openURL:(NSURL*)u options:(NSDictionary*)opts completionHandler:(void(^)(BOOL))block;
@end
@interface UIPasteboard:NSObject
+(instancetype)generalPasteboard;
@property(copy) NSString *string;
@end
extern int UIApplicationMain(int,char**,NSString*,NSString*);
@interface NSArray:NSObject
+(instancetype)arrayWithObjects:(const id[])objs count:(NSUInteger)n;
@end
@interface NSData:NSObject
-(BOOL)writeToURL:(NSURL*)u atomically:(BOOL)b;
@end
@interface UIDocumentPickerViewController:UIViewController
-(instancetype)initForExportingURLs:(NSArray*)urls asCopy:(BOOL)copy;
@end
@interface NSURL(File)
+(instancetype)fileURLWithPath:(NSString*)path;
@end
@interface NSString(Bytes)
-(NSData*)dataUsingEncoding:(NSUInteger)e;
@end
@interface UIViewController(Present)
-(void)presentViewController:(UIViewController*)vc animated:(BOOL)a completion:(void(^)(void))c;
@end
extern NSString *NSTemporaryDirectory(void);
typedef const void *CFDictionaryRef,*CFTypeRef;
extern const void *kSecClass,*kSecClassGenericPassword,*kSecAttrService,*kSecAttrAccount,*kSecAttrAccessible,*kSecAttrAccessibleWhenUnlockedThisDeviceOnly,*kSecValueData,*kSecReturnData,*kCFBooleanTrue;
extern int SecItemDelete(CFDictionaryRef);
extern int SecItemCopyMatching(CFDictionaryRef,CFTypeRef*);
extern int SecItemAdd(CFDictionaryRef,CFTypeRef*);
#define YES 1
@interface NSHTTPURLResponse(Header)
-(NSString*)valueForHTTPHeaderField:(NSString*)name;
@end
@interface NSURLResponse(Type)
-(NSString*)MIMEType;
@end
@interface NSString(Match)
-(BOOL)containsString:(NSString*)s;
@end
@interface UIControl:UIView @end
@interface UITextField:UIControl
@property(copy) NSString *text,*placeholder;
@property BOOL secureTextEntry;
@property NSInteger autocapitalizationType,autocorrectionType;
@end
@interface UIAlertAction:NSObject
+(instancetype)actionWithTitle:(NSString*)title style:(NSInteger)style handler:(void (^)(UIAlertAction*))handler;
@end
@interface UIAlertController:UIViewController
+(instancetype)alertControllerWithTitle:(NSString*)title message:(NSString*)msg preferredStyle:(NSInteger)style;
-(void)addTextFieldWithConfigurationHandler:(void (^)(UITextField*))handler;
-(void)addAction:(UIAlertAction*)action;
@end
enum {UIAlertControllerStyleAlert=1,UIAlertActionStyleDefault=0,UIAlertActionStyleCancel=1,UITextAutocapitalizationTypeNone=0,UITextAutocorrectionTypeNo=1};
@interface UIViewController(Visible)
@property(readonly) UIViewController *presentedViewController;
@end
@interface NSLayoutConstraint:NSObject
@property BOOL active;
@end
@interface NSLayoutAnchor:NSObject
-(NSLayoutConstraint*)constraintEqualToAnchor:(NSLayoutAnchor*)anchor;
@end
@interface UILayoutGuide:NSObject
@property(readonly) NSLayoutAnchor *topAnchor,*bottomAnchor,*leadingAnchor,*trailingAnchor;
@end
@interface UIView(Layout)
@property BOOL translatesAutoresizingMaskIntoConstraints;
@property(readonly) UILayoutGuide *keyboardLayoutGuide,*safeAreaLayoutGuide;
@property(readonly) NSLayoutAnchor *topAnchor,*bottomAnchor,*leadingAnchor,*trailingAnchor;
-(void)addSubview:(UIView*)view;
@end
@interface NSFileManager:NSObject
-(BOOL)fileExistsAtPath:(NSString*)p;
+(instancetype)defaultManager;
-(BOOL)createDirectoryAtURL:(NSURL*)url withIntermediateDirectories:(BOOL)dirs attributes:(NSDictionary*)attrs error:(NSError**)err;
@end
@interface NSException:NSObject
@property(readonly) NSString *name;
@end
@interface NSUserDefaults:NSObject
+(instancetype)standardUserDefaults;
-(BOOL)boolForKey:(NSString*)key;
-(void)setBool:(BOOL)b forKey:(NSString*)key;
@end
@interface NSUUID:NSObject
+(instancetype)UUID;
@property(readonly) NSString *UUIDString;
@end
@interface NSArray(Package)
@property(readonly) NSUInteger count;
-(id)objectAtIndex:(NSUInteger)i;
@end
@interface NSDictionary(Package)
@property(readonly) NSArray* allKeys;
@end
@interface NSString(Package)
-(BOOL)hasSuffix:(NSString*)s;
@end
@interface NSURL(Package)
-(NSURL*)URLByAppendingPathComponent:(NSString*)p isDirectory:(BOOL)directory;
@end

@interface NSData(Package)
-(instancetype)initWithBase64EncodedString:(NSString*)s options:(NSUInteger)opts;
@end

typedef struct { NSUInteger location,length; } NSRange;
typedef struct { CGFloat top,left,bottom,right; } UIEdgeInsets;
static inline NSRange NSMakeRange(NSUInteger l,NSUInteger n){return (NSRange){l,n};}
static inline CGRect CGRectMake(CGFloat x,CGFloat y,CGFloat w,CGFloat h){return (CGRect){{x,y},{w,h}};}
static inline UIEdgeInsets UIEdgeInsetsMake(CGFloat a,CGFloat b,CGFloat c,CGFloat d){return (UIEdgeInsets){a,b,c,d};}
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
@class UIFont,UIColor,UITextView,UIImage,UIGestureRecognizer,UIBarButtonItem,NSUndoManager,UINavigationController,UITraitCollection;
@interface NSObject(Tasks)
-(instancetype)init;
-(void)performSelector:(SEL)s withObject:(id)obj afterDelay:(double)time;
+(void)cancelPreviousPerformRequestsWithTarget:(id)target selector:(SEL)s object:(id)obj;
@end
@interface NSArray(Elements)
-(id)objectAtIndexedSubscript:(NSUInteger)i;
@property(readonly) id firstObject;
@end
@interface NSMutableArray:NSArray
+(instancetype)array;
-(void)addObject:(id)o;
@end
@interface NSNumber(Value)
+(NSNumber*)numberWithInt:(int)n;
+(NSNumber*)numberWithUnsignedInteger:(NSUInteger)n;
@property(readonly) NSInteger integerValue;
@property(readonly) double doubleValue;
@property(readonly) BOOL boolValue;
@property(readonly) NSUInteger unsignedIntegerValue;
@end
@interface NSString(More)
+(instancetype)stringWithFormat:(NSString*)format,...;
@property(readonly) NSUInteger length;
-(unsigned short)characterAtIndex:(NSUInteger)i;
-(NSString*)substringWithRange:(NSRange)r;
-(CGSize)sizeWithAttributes:(NSDictionary*)attrs;
-(void)drawAtPoint:(CGPoint)p withAttributes:(NSDictionary*)a;
@end
@interface NSData(Import)
+(instancetype)dataWithContentsOfURL:(NSURL*)u;
@property(readonly) NSUInteger length;
@end
@interface NSURL(Name)
@property(readonly) NSString *lastPathComponent;
-(BOOL)startAccessingSecurityScopedResource;
-(void)stopAccessingSecurityScopedResource;
@end
@interface NSUndoManager:NSObject
-(void)undo;
-(void)redo;
-(void)removeAllActions;
@end
@interface NSRegularExpression:NSObject
+(instancetype)regularExpressionWithPattern:(NSString*)p options:(NSUInteger)opts error:(NSError**)err;
-(NSArray*)matchesInString:(NSString*)s options:(NSUInteger)o range:(NSRange)r;
@end
@interface NSTextCheckingResult:NSObject
@property(readonly) NSRange range;
-(NSRange)rangeAtIndex:(NSUInteger)i;
@end
@interface NSTextStorage:NSObject
@property(readonly) NSUInteger length;
-(void)addAttribute:(NSString*)key value:(id)v range:(NSRange)r;
-(void)beginEditing;
-(void)endEditing;
@end
extern NSString *const NSFontAttributeName,*const NSForegroundColorAttributeName;
@interface UIColor:NSObject
+(instancetype)systemBackgroundColor;
+(instancetype)secondarySystemBackgroundColor;
+(instancetype)systemGroupedBackgroundColor;
+(instancetype)separatorColor;
+(instancetype)labelColor;
+(instancetype)secondaryLabelColor;
+(instancetype)tertiaryLabelColor;
+(instancetype)systemBlueColor;
+(instancetype)systemPinkColor;
+(instancetype)systemPurpleColor;
+(instancetype)systemGreenColor;
+(instancetype)systemOrangeColor;
+(instancetype)systemRedColor;
+(instancetype)systemIndigoColor;
@end
@interface UIImage:NSObject
+(instancetype)systemImageNamed:(NSString*)name;
@end
@interface UIFont:NSObject
+(instancetype)monospacedSystemFontOfSize:(CGFloat)s weight:(CGFloat)w;
+(instancetype)systemFontOfSize:(CGFloat)s weight:(CGFloat)w;
@property(readonly) CGFloat pointSize;
@end
@interface UIResponder(Editing)
-(BOOL)resignFirstResponder;
-(BOOL)becomeFirstResponder;
-(BOOL)isFirstResponder;
@property(readonly) NSUndoManager *undoManager;
@end
@interface UIView(Visual)
@property CGRect frame;
@property BOOL hidden,clipsToBounds,userInteractionEnabled;
@property CGFloat alpha;
@property(strong) UIColor *backgroundColor,*tintColor;
@property(readonly) UIWindow* window;
@property(copy) NSString *accessibilityLabel;
-(instancetype)initWithFrame:(CGRect)r;
-(void)setNeedsLayout;
-(void)setNeedsDisplay;
-(void)layoutIfNeeded;
-(void)layoutSubviews;
-(void)drawRect:(CGRect)r;
-(void)addGestureRecognizer:(UIGestureRecognizer*)r;
-(BOOL)endEditing:(BOOL)f;
+(void)animateWithDuration:(double)d animations:(void(^)(void))block;
@end
@interface UIGestureRecognizer:NSObject
-(instancetype)initWithTarget:(id)t action:(SEL)a;
@property(readonly) NSInteger state;
@end
@interface UIPanGestureRecognizer:UIGestureRecognizer
-(CGPoint)translationInView:(UIView*)v;
@end
@interface UILabel:UIView
@property(copy) NSString *text;
@property(strong) UIColor *textColor;
@property(strong) UIFont *font;
@property NSInteger numberOfLines,textAlignment;
@end
@interface UIImageView:UIView
@property(strong) UIImage *image;
@end
@interface UIScrollView(Scroll)
@property CGPoint contentOffset;
@property NSInteger keyboardDismissMode;
@property CGSize contentSize;
@end
@interface NSTextContainer:NSObject @end
@interface NSLayoutManager:NSObject
@property(readonly) NSUInteger numberOfGlyphs;
-(NSUInteger)glyphIndexForCharacterAtIndex:(NSUInteger)i;
-(CGRect)lineFragmentRectForGlyphAtIndex:(NSUInteger)i effectiveRange:(NSRange*)range;
@property(readonly) CGRect extraLineFragmentRect;
@end
@interface UIFindInteraction:NSObject
-(void)presentFindNavigatorShowingReplace:(BOOL)replace;
@end
@protocol UITextViewDelegate @end
@interface UITextView:UIScrollView
@property(copy) NSString *text;
@property(strong) UIFont *font;
@property(strong) UIColor *textColor;
@property BOOL editable,selectable,findInteractionEnabled;
@property NSInteger autocorrectionType,autocapitalizationType,smartQuotesType,smartDashesType,spellCheckingType,smartInsertDeleteType;
@property(strong) UIView *inputAccessoryView;
@property UIEdgeInsets textContainerInset;
@property NSRange selectedRange;
@property(weak) id delegate;
@property(readonly) id markedTextRange;
@property(readonly) NSTextStorage *textStorage;
@property(readonly) NSLayoutManager *layoutManager;
@property(readonly) UIFindInteraction *findInteraction;
-(void)insertText:(NSString*)s;
-(void)scrollRangeToVisible:(NSRange)r;
@end
@interface UINavigationItem:NSObject
@property(copy) NSArray *leftBarButtonItems,*rightBarButtonItems;
@property(strong) UIBarButtonItem *leftBarButtonItem,*rightBarButtonItem;
@end
@interface UIViewController(Controls)
@property(copy) NSString *title;
@property NSInteger modalPresentationStyle,overrideUserInterfaceStyle;
@property(getter=isModalInPresentation) BOOL modalInPresentation;
@property(readonly) UINavigationController *navigationController;
@property(readonly) UINavigationItem *navigationItem;
-(void)loadView;
-(void)viewDidLoad;
-(void)viewDidLayoutSubviews;
-(void)viewDidAppear:(BOOL)b;
-(void)addChildViewController:(UIViewController*)vc;
-(void)didMoveToParentViewController:(UIViewController*)vc;
-(void)dismissViewControllerAnimated:(BOOL)b completion:(void(^)(void))block;
@end
@interface UINavigationController:UIViewController
-(instancetype)initWithRootViewController:(UIViewController*)v;
@end
@interface UIBarButtonItem:NSObject
-(instancetype)initWithTitle:(NSString*)t style:(NSInteger)s target:(id)b action:(SEL)a;
-(instancetype)initWithImage:(UIImage*)i style:(NSInteger)s target:(id)t action:(SEL)a;
-(instancetype)initWithBarButtonSystemItem:(NSInteger)i target:(id)t action:(SEL)a;
-(instancetype)initWithCustomView:(UIView*)v;
@property(copy) NSString *title,*accessibilityLabel;
@property NSInteger tag;
@property(strong) UIColor *tintColor;
@property(getter=isEnabled) BOOL enabled;
@end
@interface UIToolbar:UIView
@property(copy) NSArray *items;
@end
@interface NSIndexPath:NSObject
@property(readonly) NSInteger row;
@end
@interface UITableView:UIScrollView
@property CGFloat rowHeight,estimatedRowHeight;
-(void)reloadData;
-(void)deselectRowAtIndexPath:(NSIndexPath*)p animated:(BOOL)a;
@end
@interface UITableViewCell:UIView
-(instancetype)initWithStyle:(NSInteger)s reuseIdentifier:(NSString*)i;
@property(readonly) UILabel *textLabel,*detailTextLabel;
@property(readonly) UIImageView *imageView;
@property NSInteger accessoryType,selectionStyle;
@end
@interface UITableViewController:UIViewController
-(instancetype)initWithStyle:(NSInteger)s;
@property(strong) UITableView *tableView;
@end
@interface UIAlertController(Fields)
@property(readonly) NSArray *textFields;
@end
@protocol UIDocumentPickerDelegate @end
@interface UIDocumentPickerViewController(Import)
-(instancetype)initWithDocumentTypes:(NSArray*)types inMode:(NSInteger)mode;
@property(weak) id delegate;
@end
enum {UIBarButtonSystemItemFlexibleSpace=5,UIBarButtonItemStylePlain=0,UIBarButtonItemStyleDone=2,UITableViewStylePlain=0,UITableViewStyleInsetGrouped=2,UITableViewCellStyleSubtitle=3,UITableViewCellAccessoryCheckmark=3,UITableViewCellAccessoryDisclosureIndicator=1,UITableViewCellSelectionStyleNone=0,UIAlertActionStyleDestructive=2,UIModalPresentationFormSheet=2,UIDocumentPickerModeImport=0,UIUserInterfaceStyleLight=1,UIUserInterfaceStyleUnspecified=0,UIGestureRecognizerStateBegan=1,UIScrollViewKeyboardDismissModeInteractive=2};


@interface UIKeyCommand:NSObject
+(instancetype)keyCommandWithInput:(NSString*)s modifierFlags:(NSUInteger)flags action:(SEL)action;
@end
@interface UINavigationItem(Title)
@property(strong) UIView *titleView;
@end
enum { UIKeyModifierShift=1<<17, UIKeyModifierCommand=1<<20 };


@interface NSNumber(AXDouble)
+(NSNumber*)numberWithDouble:(double)n;
+(NSNumber*)numberWithBool:(BOOL)b;
@end
@interface NSString(AXIO)
+(instancetype)stringWithContentsOfURL:(NSURL*)url encoding:(NSUInteger)enc error:(NSError**)e;
-(BOOL)writeToURL:(NSURL*)url atomically:(BOOL)b encoding:(NSUInteger)enc error:(NSError**)e;
@end
@interface NSFileManager(AXIO)
-(NSArray*)URLsForDirectory:(NSUInteger)dir inDomains:(NSUInteger)domains;
@end
@interface NSJSONSerialization(AXRead)
+(id)JSONObjectWithData:(NSData*)data options:(NSUInteger)o error:(NSError**)e;
@end
@interface JSValue:NSObject
-(JSValue*)callWithArguments:(NSArray*)args;
-(NSString*)toString;
-(BOOL)toBool;
@end
@interface JSContext:NSObject
@property(strong) JSValue *exception;
-(JSValue*)evaluateScript:(NSString*)s;
-(JSValue*)objectForKeyedSubscript:(id)key;
-(void)setObject:(id)obj forKeyedSubscript:(id)key;
@end
@interface NSOperationQueue(AXJobs)
@property NSInteger maxConcurrentOperationCount;
@property(readonly) NSUInteger operationCount;
@end
@interface CALayer:NSObject
@property CGFloat cornerRadius;
@end
@interface UIView(AXPanel)
@property(readonly) CALayer *layer;
@property NSInteger tag;
@property NSInteger contentMode;
-(CGSize)sizeThatFits:(CGSize)size;
-(void)removeFromSuperview;
@end
@interface UIControl(AXEvents)
@property(getter=isEnabled) BOOL enabled;
-(void)addTarget:(id)t action:(SEL)a forControlEvents:(NSUInteger)events;
@end
@interface UIButton:UIControl
+(instancetype)buttonWithType:(NSInteger)t;
-(void)setTitle:(NSString*)title forState:(NSUInteger)state;
-(void)setTitleColor:(UIColor*)color forState:(NSUInteger)state;
@property(readonly) UILabel *titleLabel;
@end
@interface UITextField(AXEvents)
@property NSInteger borderStyle;
@property(readonly) id markedTextRange;
@end
@interface UISwitch:UIControl
@property(getter=isOn) BOOL on;
@end
@interface UIStepper:UIControl
@property double value,minimumValue,maximumValue,stepValue;
@end
@interface UISlider:UIControl
@property float value,minimumValue,maximumValue;
@end
@interface UIProgressView:UIView
@property float progress;
@end
@interface UIColor(AX)
+(instancetype)whiteColor;
+(instancetype)blackColor;
+(instancetype)systemYellowColor;
+(instancetype)systemTealColor;
+(instancetype)systemMintColor;
+(instancetype)systemGrayColor;
@end
@interface NSMutableDictionary:NSDictionary
+(instancetype)dictionary;
-(void)setObject:(id)o forKeyedSubscript:(id)key;
@end
@interface UIImage(Scale)
-(UIImage*)imageWithRenderingMode:(NSInteger)m;
@end
@interface UITapGestureRecognizer:UIGestureRecognizer @end
@interface UIGestureRecognizer(AXView)
@property(readonly) UIView *view;
@end
enum { UIControlEventValueChanged=1<<12,UIControlEventEditingChanged=1<<17,UIControlEventEditingDidEndOnExit=1<<19,UIControlEventTouchUpInside=1<<6,UIButtonTypeSystem=1,UIControlStateNormal=0,UITextBorderStyleRoundedRect=3,UIViewContentModeScaleAspectFit=1, NSDocumentDirectory=9,NSUserDomainMask=1 };

@interface UISegmentedControl:UIControl
-(instancetype)initWithItems:(NSArray*)items;
@property NSInteger selectedSegmentIndex;
@property(readonly) NSUInteger numberOfSegments;
-(void)removeAllSegments;
-(void)insertSegmentWithTitle:(NSString*)t atIndex:(NSUInteger)i animated:(BOOL)animated;
-(void)setTitle:(NSString*)t forSegmentAtIndex:(NSUInteger)i;
@end

// iOS 16+ UIKit menu and list APIs (Linux ABI only).
enum {UIMenuOptionsDisplayInline=1, UIMenuElementAttributesDestructive=2,
      UIMenuElementStateOn=1, UITableViewCellSeparatorStyleNone=0,
      NSLineBreakByTruncatingMiddle=5};
typedef struct {CGFloat top,leading,bottom,trailing;} NSDirectionalEdgeInsets;
@interface UIMenu:NSObject
+(instancetype)menuWithTitle:(NSString*)title image:(UIImage*)img identifier:(NSString*)ident options:(NSUInteger)o children:(NSArray*)c;
@end
@interface UIAction:NSObject
+(instancetype)actionWithTitle:(NSString*)title image:(UIImage*)img identifier:(NSString*)ident handler:(void(^)(UIAction*))handler;
@property NSUInteger attributes;
@property NSInteger state;
@property(copy) NSString *subtitle;
@end
@interface UIButton(AXMenu)
@property(strong) UIMenu *menu;
@property BOOL showsMenuAsPrimaryAction;
-(void)setImage:(UIImage*)image forState:(NSUInteger)s;
@end
@interface UIBarButtonItem(AXMenu)
-(instancetype)initWithImage:(UIImage*)image menu:(UIMenu*)menu;
@end
@interface UIColor(AXSidebar)
+(instancetype)clearColor;
+(instancetype)systemGray5Color;
-(UIColor*)colorWithAlphaComponent:(CGFloat)a;
@end
@interface UITableView(AXSidebar)
@property NSInteger separatorStyle;
@property(strong) UIView *tableHeaderView;
@end
@interface NSIndexPath(AXSection)
@property(readonly) NSInteger section;
@end
@interface UIBackgroundConfiguration:NSObject
+(instancetype)clearConfiguration;
@property(strong) UIColor *backgroundColor;
@property CGFloat cornerRadius;
@property NSDirectionalEdgeInsets backgroundInsets;
@end
@interface UIListContentTextProperties:NSObject
@property(strong) UIColor *color;
@property(strong) UIFont *font;
@property NSInteger numberOfLines,lineBreakMode;
@end
@interface UIListContentImageProperties:NSObject
@property(strong) UIColor *tintColor;
@property CGSize reservedLayoutSize;
@end
@interface UIListContentConfiguration:NSObject
+(instancetype)sidebarCellConfiguration;
+(instancetype)subtitleCellConfiguration;
@property(copy) NSString *text,*secondaryText;
@property(strong) UIImage *image;
@property(readonly) UIListContentTextProperties *textProperties,*secondaryTextProperties;
@property(readonly) UIListContentImageProperties *imageProperties;
@property NSDirectionalEdgeInsets directionalLayoutMargins;
@property CGFloat imageToTextPadding;
@end
@interface UITableViewCell(AXContent)
@property(strong) UIView *accessoryView;
@property(copy) UIListContentConfiguration *contentConfiguration;
@property(copy) UIBackgroundConfiguration *backgroundConfiguration;
@end
@interface UIImage(AXIcon)
+(instancetype)imageNamed:(NSString*)name;
@end
@interface UILabel(AXTruncation)
@property NSInteger lineBreakMode;
@end
@interface UIView(AXAccess)
@property(copy) NSString *accessibilityValue;
@end
@interface UIFont(AXType)
+(instancetype)preferredFontForTextStyle:(NSString*)style;
@end
extern NSString *const UIFontTextStyleBody,*const UIFontTextStyleHeadline,*const UIFontTextStyleSubheadline;
