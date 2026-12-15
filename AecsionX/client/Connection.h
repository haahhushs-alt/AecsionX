#if __has_include(<UIKit/UIKit.h>)
@import AuthenticationServices;
#import <CommonCrypto/CommonDigest.h>
#import <sys/socket.h>
#import <netinet/in.h>
#import <unistd.h>
#import <poll.h>
#import <string.h>
#else
typedef const void *CFDataRef,*SecKeyRef;
extern const void *kSecAttrKeyType,*kSecAttrKeyTypeRSA,*kSecAttrKeyClass,*kSecAttrKeyClassPublic,*kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256;
extern SecKeyRef SecKeyCreateWithData(CFDataRef,CFDictionaryRef,void*);
extern BOOL SecKeyVerifySignature(SecKeyRef,const void*,CFDataRef,CFDataRef,void*);
extern void CFRelease(const void*);
extern unsigned char *CC_SHA256(const void*,unsigned int,unsigned char*);
@interface NSData(AI)
@property(readonly) const void *bytes;
+(instancetype)dataWithBytes:(const void*)b length:(NSUInteger)n;
-(NSString*)base64EncodedStringWithOptions:(NSUInteger)opt;
@end
@interface NSString(AI)
+(instancetype)stringWithUTF8String:(const char*)s;
@end
@protocol ASWebAuthenticationPresentationContextProviding @end
@interface ASWebAuthenticationSession:NSObject
-(instancetype)initWithURL:(NSURL*)u callbackURLScheme:(NSString*)scheme completionHandler:(void(^)(NSURL*,NSError*))done;
@property(weak) id presentationContextProvider;
-(BOOL)start;
-(void)cancel;
@end
@protocol NSURLSessionTaskDelegate @end
@class NSURLSessionTask;
@interface NSURLSession(AI)
+(instancetype)sessionWithConfiguration:(NSURLSessionConfiguration*)c delegate:(id)d delegateQueue:(NSOperationQueue*)q;
-(void)invalidateAndCancel;
@end
typedef unsigned int socklen_t;
struct sockaddr;
struct sockaddr_in{unsigned char sin_len,sin_family;unsigned short sin_port;struct{unsigned int s_addr;}sin_addr;char sin_zero[8];};
struct pollfd{int fd;short events,revents;};
enum {AF_INET=2,SOCK_STREAM=1,SOL_SOCKET=65535,SO_NOSIGPIPE=0x1022,POLLIN=1};
extern int socket(int,int,int),bind(int,const struct sockaddr*,socklen_t),getsockname(int,struct sockaddr*,socklen_t*),listen(int,int),accept(int,struct sockaddr*,socklen_t*),close(int),poll(struct pollfd*,unsigned int,int),setsockopt(int,int,int,const void*,socklen_t);
extern long recv(int,void*,unsigned long,int),send(int,const void*,unsigned long,int);
extern char *strstr(const char*,const char*),*strchr(const char*,int);
extern int strncmp(const char*,const char*,unsigned long);
#endif

static void installCrypto(JSContext *ctx){
    ctx[@"axDigest"]=^NSString*(NSString *value){
        NSData *input=[value dataUsingEncoding:NSUTF8StringEncoding];unsigned char buf[32];
        CC_SHA256(input.bytes,(unsigned int)input.length,buf);
        return [[NSData dataWithBytes:buf length:32] base64EncodedStringWithOptions:0];
    };
    ctx[@"axVerify"]=^BOOL(NSString *der,NSString *message,NSString *signature){
        NSData *pub=[[NSData alloc] initWithBase64EncodedString:der options:0],*sig=[[NSData alloc] initWithBase64EncodedString:signature options:0];
        if(!pub||!sig)return NO;
        NSDictionary *attrs=@{(__bridge id)kSecAttrKeyType:(__bridge id)kSecAttrKeyTypeRSA,(__bridge id)kSecAttrKeyClass:(__bridge id)kSecAttrKeyClassPublic};
        SecKeyRef key=SecKeyCreateWithData((__bridge CFDataRef)pub,(__bridge CFDictionaryRef)attrs,NULL);
        if(!key)return NO;
        NSData *msg=[message dataUsingEncoding:NSUTF8StringEncoding];
        BOOL ok=SecKeyVerifySignature(key,kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256,(__bridge CFDataRef)msg,(__bridge CFDataRef)sig,NULL);
        CFRelease(key);return ok;
    };
}
typedef void (^AXReply)(id,NSString*);
@interface AXConnection:NSObject<ASWebAuthenticationPresentationContextProviding,NSURLSessionTaskDelegate>
@property(weak) UIWindow *window;
@property(strong) ASWebAuthenticationSession *browser;
@property(strong) NSURLSession *network;
@property(copy) AXReply pending;
@property(atomic) NSInteger ticket;
@end
@implementation AXConnection
-(UIWindow*)presentationAnchorForWebAuthenticationSession:(ASWebAuthenticationSession*)session{return self.window;}
-(void)URLSession:(NSURLSession*)session task:(NSURLSessionTask*)task willPerformHTTPRedirection:(NSHTTPURLResponse*)response newRequest:(NSURLRequest*)request completionHandler:(void (^)(NSURLRequest*))completionHandler{completionHandler(nil);}
-(void)finish:(id)value error:(NSString*)error{
    self.ticket++;AXReply reply=self.pending;self.pending=nil;
    [self.browser cancel];self.browser=nil;
    if(reply)reply(value,error);
}
-(void)stop{
    [self.network invalidateAndCancel];self.network=nil;
    [self finish:nil error:@"已取消登录"];
}
-(void)login:(NSDictionary*)args reply:(AXReply)reply{
    NSString *base=args[@"url"];
    if(![base hasPrefix:@"https://auth.openai.com/api/accounts/authorize?"]||self.pending){reply(nil,@"登录请求不可用");return;}
    int server=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr_in addr={0};addr.sin_len=sizeof(addr);addr.sin_family=AF_INET;addr.sin_addr.s_addr=0x0100007f;
    socklen_t len=sizeof(addr);
    if(server<0||bind(server,(struct sockaddr*)&addr,len)||listen(server,3)||getsockname(server,(struct sockaddr*)&addr,&len)){
        if(server>=0)close(server);reply(nil,@"无法打开本机登录回调");return;
    }
    int port=__builtin_bswap16(addr.sin_port);
    NSString *redirect=[NSString stringWithFormat:@"http://127.0.0.1:%d/auth/callback",port];
    NSString *url=[NSString stringWithFormat:@"%@&redirect_uri=http%%3A%%2F%%2F127.0.0.1%%3A%d%%2Fauth%%2Fcallback",base,port];
    self.pending=reply;NSInteger t=++self.ticket;
    __weak AXConnection *weak=self;
    self.browser=[[ASWebAuthenticationSession alloc] initWithURL:[NSURL URLWithString:url] callbackURLScheme:nil completionHandler:^(NSURL *u,NSError *err){
        [[NSOperationQueue mainQueue] addOperationWithBlock:^{if(weak.ticket==t)[weak finish:nil error:@"登录已取消或未完成"];}];
    }];
    self.browser.presentationContextProvider=self;
    if(![self.browser start]){close(server);[self finish:nil error:@"无法打开系统授权窗口"];return;}
    NSOperationQueue *queue=[NSOperationQueue new];
    [queue addOperationWithBlock:^{
        NSString *query=nil;
        for(int i=0;i<900&&weak.ticket==t&&!query;i++){
            struct pollfd wait={server,POLLIN,0};
            if(poll(&wait,1,250)<=0||!(wait.revents&POLLIN))continue;
            int fd=accept(server,NULL,NULL);if(fd<0)continue;
            int yes=1;setsockopt(fd,SOL_SOCKET,SO_NOSIGPIPE,&yes,sizeof(yes));
            char bytes[16384];int count=0;bytes[0]=0;
            for(int j=0;j<16&&count<16383&&!strstr(bytes,"\r\n\r\n");j++){
                struct pollfd check={fd,POLLIN,0};if(poll(&check,1,600)<=0)break;
                long n=recv(fd,bytes+count,16383-count,0);if(n<=0)break;
                count+=(int)n;bytes[count]=0;
            }
            if(!strncmp(bytes,"GET /auth/callback?",19)){
                char *end=strchr(bytes+19,' ');
                if(end){
                    *end=0;NSString *candidate=[NSString stringWithUTF8String:bytes+19];
                    if([candidate containsString:[@"state=" stringByAppendingString:args[@"state"]]])query=candidate;
                }
            }
            const char ok[]="HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nCache-Control: no-store\r\nConnection: close\r\n\r\nReturn to AecsionX.";
            if(query)send(fd,ok,sizeof(ok)-1,0);close(fd);
        }
        close(server);
        [[NSOperationQueue mainQueue] addOperationWithBlock:^{
            if(weak.ticket==t)[weak finish:query?@{@"query":query,@"redirect":redirect}:nil error:query?nil:@"登录超时，请重新连接"];
        }];
    }];
}
-(void)http:(NSDictionary*)args reply:(AXReply)reply{
    NSURL *url=[NSURL URLWithString:args[@"url"]];
    if(!eq(url.scheme,@"https")||!url.host.length){reply(nil,@"仅允许 HTTPS 服务");return;}
    NSMutableURLRequest *request=[NSMutableURLRequest requestWithURL:url];request.timeoutInterval=120;
    NSString *key=args[@"key"],*body=args[@"body"];
    if(key.length)[request setValue:[@"Bearer " stringByAppendingString:key] forHTTPHeaderField:@"Authorization"];
    if(body){
        request.HTTPMethod=@"POST";request.HTTPBody=[body dataUsingEncoding:NSUTF8StringEncoding];
        [request setValue:[args[@"encoded"] boolValue]?@"application/x-www-form-urlencoded":@"application/json" forHTTPHeaderField:@"Content-Type"];
    }
    NSURLSession *s=[NSURLSession sessionWithConfiguration:NSURLSessionConfiguration.ephemeralSessionConfiguration delegate:self delegateQueue:nil];
    self.network=s;
    [[s dataTaskWithRequest:request completionHandler:^(NSData *data,NSURLResponse *res,NSError *err){
        if(err||data.length>8388608){reply(nil,err?@"网络请求失败或超时，请检查连接。":@"回复过大");return;}
        NSString *text=[[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding];
        reply(@{@"status":@([(NSHTTPURLResponse*)res statusCode]),@"body":text?:@""},nil);
    }] resume];
    [s finishTasksAndInvalidate];
}
@end
