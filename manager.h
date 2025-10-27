#pragma once
#include"identity.h"
#include"globalFile.h"
#include"student.h"
#include"teacher.h"
#include"computerRoom.h"
#include<vector>

class Manager :public Identity {
public:
	Manager();

	Manager(string name, string pwd);

	virtual void operMenu();

	//添加账号
	void addPerson();

	//查看账号
	void showPerson();

	//查看机房信息
	void showComputer();

	//清空预约
	void cleanFile();

	//初始化容器
	void Initvector();

	//学生vector
	vector<Student>vStu;

	//教师vector
	vector<Teacher>vTch;

	//检测id是否重复
	bool checkRepeat(int Id, int type);

	//机房容器
	vector<ComputerRoom>vCpt;
	
};