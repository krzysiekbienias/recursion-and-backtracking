#include <string>
#include <vector>

static void backtrack(int index, const std::string & digitsComb, const std::vector<std::string>& mapping,
               std::string& current, std::vector<std::string>& result){
    if(index==digitsComb.size()){
        result.push_back(current);
        return;
    }
    int digit =digitsComb[index]-'0';
    std::string lettersPerDigit=mapping[digit];
    for (char c:lettersPerDigit){
        current.push_back(c);
        backtrack(index+1, digitsComb, mapping, current, result);
        current.pop_back();
    }
}


std::vector<std::string> letterCombinations(const std::string &digitsComb) {
    //edge case
    std::vector<std::string> mapping={
        "0",
        "1",
        "abc",
        "def",
        "ghi",
        "jkl",
        "mno",
        "pqrs",
        "tuv",
        "wxyz"
    };

    std::vector<std::string> result;
    std::string current;
    backtrack(0, digitsComb, mapping, current, result);
    return result;

}




