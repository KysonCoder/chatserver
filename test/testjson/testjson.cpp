#include "json.hpp"
using json = nlohmann::json;

#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

string fun()
{
    json js;
    js["msg_type"] = 2;
    js["from"] = "zhang san";
    js["to"] = "li si";
    js["msg"] = "hello";

    //转成字符串  可以在网络中发送
    string sendBuf = js.dump();
    // cout << sendBuf.c_str() << endl;

    return sendBuf;
}

string fun1()
{
    json js;
    // 直接序列化一个vector容器
    vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(5); 
    js["list"] = vec;
    // 直接序列化一个map容器
    map<int, string> m;
    m.insert({1, "黄山"});
    m.insert({2, "华山"});
    m.insert({3, "泰山"});
    js["path"] = m;
    
    return js.dump();
}

int main()
{
    string recvbuf = fun1();
    json jsbuf = json::parse(recvbuf);

    vector<int> vec = jsbuf["list"];
    for(int i : vec){
        cout << i << "  ";
    }
    cout << endl;

    map<int, string> mp = jsbuf["path"];
    for(auto i : mp){
        cout << i.first << " " << i.second << " ";
    }
    cout << endl;
  
    return 0;
}
