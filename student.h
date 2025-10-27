#pragma once
#include"identity.h"
#include"globalFile.h"
#include"computerRoom.h"
#include"orderFile.h"
#include<vector>

class Student :public Identity {
public:
	int m_StuId; //学号	

	Student();

	Student(int id, string name, string pwd);

	virtual void operMenu();

	//申请预约
	void applyOrder();

	//查看个人预约
	void showMyOrder();

	//查看所有预约
	void showAllOrder();

	//取消预约
	void cancelOrder();

	//电脑房容器
	vector<ComputerRoom> vCom;
};