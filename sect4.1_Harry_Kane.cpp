#include <iostream>

using namespace std;

class Player {
protected:
    string name;
    bool gender;
public:
    /* 课件上第一个参数使用了 string n，是课件空间问题
     * 实际上可以考虑const + &来阻止调用拷贝构造函数，
     * 也可以使用const char * 直接代入字符串常量（因为string类有这样的构造函数）
     */
    Player(const string &n = "", bool g = true) : name(n) {
        this->gender = g;
        cout << "Player " << this->name << " registered" << endl;
    }

    ~Player(){
        cout << "The registration of player " << this->name << " canceled" << endl;
    }
};

class Uniform {
private:
    int number;
public:
    Uniform(int number = 0) {
        this->number = number;
        cout << "Uniform " << this->number << " registered" << endl;
    }

    ~Uniform() {
        cout << "Uniform " << this->number << " canceled" << endl;
    }

    friend class FbPlayer;
};

class FbPlayer : public Player {
    Uniform uniform;
public:
    /* 构造函数头行会报警告：uniform 会在基类 Player 之后初始化
     * （符合先基类相关后自身相关 & 先组合对象后自身的规则）
     * 注意构造顺序总是与初始化列表顺序无关
     */
    FbPlayer(const string &n = "", bool g = true, int num = 0) : uniform(num), Player(n, g) {
        cout << "Player " << this->name << " with number " << this->uniform.number << " registered" << endl;
    }

    ~FbPlayer() {
        cout << "The registration of player " << this->name << " with number " << this->uniform.number << " canceled" << endl;
    }
};

int main() {
    FbPlayer Harry("Harry Kane", true, 9);
    return 0;
}
