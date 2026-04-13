#include <string>
#include <vector>

static void backtrack(const std::string& str, int idx,int seg,std::string currentIP, std::vector<std::string> &res) {
    if (idx==str.size() && seg==4) {
        res.push_back(currentIP);
        return ;
    }
    if (seg==4) return ;//if we already have 4 segments but not reach end of the string.
    for (int len = 1; len <=3 ; ++len) {
        if (idx+len>str.size()) break;
        std::string part=str.substr(idx,len);
        if (part.size()>1 && part[0]=='0')break;
        int partInt=stoi(part);
        if (partInt>255) break;
        std::string separator=seg>0?".":"";
        std::string nextIP=currentIP+separator+part;
        backtrack(str,idx+len,seg+1,nextIP,res);
    }
}

std::vector<std::string> validIPAddresses(std::string str) {
    std::vector<std::string> res;
    if (str.size()<4 || str.size()>12)
        return {};
    backtrack(str,0,0,"",res);
    return res;
}

