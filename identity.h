#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include<algorithm>
using namespace std;
class Identity {
public:
	//虚函数 开始菜单
	virtual void operMenu() = 0;

	string m_Name;
	string m_Pwd;
};