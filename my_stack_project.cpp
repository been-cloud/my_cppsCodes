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
    char ch = this->str[--len];
    this->str[len] = '\0';
    return ch;
  }

  
