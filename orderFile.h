#pragma once
#include<iostream>
#include<fstream>
#include"globalFile.h"
#include<string>

#include<map>
using namespace std;

class OrderFile {
public:
	map<int, map<string, string>> m_Orderdata;

	//预约条数
	int m_size;

	OrderFile();

	//更新预约记录
	void updataOrder();
};