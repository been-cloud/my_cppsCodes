#include<iostream>
#include<cstring> //用于strlen的使用

using namespace std;

class Stack{
  char str[30];
  int len;
public:
  Stack(int len=0){
    this->len = len;
  }
  ~Stack(){};
  void push(char ch){ //字符入栈
    this->str[len++] = ch;
  }
  void isEmpty() const{ //字符出栈
    return this->len <= 0;
  }
  char pop(){
    if(isEmpty()) return '\0';
    char ch = this->str[--len];//这个是对应下标--len
    this->str[len] = '\0';
    return ch;
  }
int main(){
  string str;
  Stack st; //创建一个栈
for(int i=0;i<(int)strlen(str);i++){
  if(str[i] == '('){
    st.push(str[i]);
  }
  else if(str[i]==')'){
    char ch=st.pop();
    if(ch!=')'){
      cout<<"Not Balanced"<<endl;
      return 0;
    }
  }
}
if(st.isEmpty()){
  cout << "Balanced"" << endl;
}
return 0;
}
  
