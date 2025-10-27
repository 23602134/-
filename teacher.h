#pragma once
#include"identity.h"
#include"orderFile.h"
#include<vector>

class Teacher :public Identity {
public:
	int empId; //职工号	

	Teacher();

	Teacher(int id, string name, string pwd);

	virtual void operMenu();

	//查看所有预约
	void showAllOrder();

	//审核预约
	void validOrder();

	
};