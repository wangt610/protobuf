#include<iostream>
using namespace std;
#include"a.pb.h"
int main(){
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    fixbug::ceshi a;
    a.set_age(12);
    a.set_msg("hello wangt",strlen("hello wangt"));
    //序列化 对象到二进制
    string b;
    a.SerializePartialToString(&b);
    cout<<b.size()<<endl;
    //反序列化 二进制到对象
    fixbug::ceshi c;
    c.ParseFromString(b);
    cout<<"msg字段内容为："<<c.msg()<<endl;
    cout<<"age字段内容为："<<c.age()<<endl;
    google::protobuf::ShutdownProtobufLibrary();
    return 0;
}