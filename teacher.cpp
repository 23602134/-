#include"teacher.h"

Teacher::Teacher() {

}

Teacher::Teacher(int id, string name, string pwd) {
	empId = id;
	m_Name = name;
	m_Pwd = pwd;
}

void Teacher::operMenu() {
	cout << "欢迎老师：" << m_Name << "登录！" << endl;
	cout << "\t\t*******************************" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        1.查看所有预约       *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        2.审核预约           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        0.注销登录           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*******************************" << endl;
}

//查看所有预约
void Teacher::showAllOrder() {
	OrderFile of;
	if (of.m_size == 0) {
		cout << "当前无预约信息" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < of.m_size; i++) {
		cout << i + 1 << "、";
		cout << " 学生姓名：" << of.m_Orderdata[i]["stuNAME"];
		cout << " 学号：" << of.m_Orderdata[i]["stuID"];
		cout << "预约日期 周" << of.m_Orderdata[i]["date"];
		cout << " 时间段：" << (of.m_Orderdata[i]["interval"] == "1" ? "上午" : "下午");
		cout << " 机房：" << of.m_Orderdata[i]["roomID"];
		cout << " 状态：";
		if (of.m_Orderdata[i]["status"] == "1") {
			cout << "审核中" << endl;
		}
		if (of.m_Orderdata[i]["status"] == "2") {
			cout << "预约成功" << endl;
		}
		if (of.m_Orderdata[i]["status"] == "0") {
			cout << "已取消预约" << endl;
		}
		if (of.m_Orderdata[i]["status"] == "-1") {
			cout << "预约失败" << endl;
		}
	}
	system("pause");
	system("cls");
}

//审核预约
void Teacher::validOrder() {
	OrderFile of;
	if (of.m_size == 0) {
		cout << "无预约记录" << endl;
		system("pause");
		system("cls");
		return;
	}
	vector<int> v;
	int index = 1;
	int count = 0;;//用于记录是否有可审核的预约
	for (int i = 0; i < of.m_size; i++) {
		if (of.m_Orderdata[i]["status"] == "1") {
			v.push_back(i);//记录合规的记录对应的序号
			cout << index++ << "、";//表示记录前的序号//??前置递增还是后置递增
			cout << "预约日期 周" << of.m_Orderdata[i]["date"];
			cout << " 时间段：" << (of.m_Orderdata[i]["interval"] == "1" ? "上午" : "下午");
			cout << " 机房：" << of.m_Orderdata[i]["roomID"];
			cout << " 状态：审核中";
			count++;
		}
	}
	if (count == 0) {
		cout << "当前无可审核的预约" << endl;
		system("pause");
		system("cls");
		return;
	}
	while (true) {
		cout << "请输入要审核的预约记录序号,或按0返回" << endl;
		int select = 0;
		int ret = 0;
		cin >> select;
		if (select >= 0 and select <= v.size()) {
			if (select == 0) {
				cout << "成功退出审核" << endl;
				system("pause");
				system("cls");
				return;
			}
			cout << "请输入审核结果：" << endl;
			cout << "1、通过" << endl;
			cout << "2、不通过" << endl;
			cin >> ret;
			if (ret == 1) {
				of.m_Orderdata[v[select-1]]["status"] = "2";
			}
			else if (ret == 2) {
				of.m_Orderdata[v[select-1]]["status"] = "-1";
			}
			else {
				cout << "请输入有效数字" << endl;
				system("pause");
			}
			of.updataOrder();
			cout << "审核完毕" << endl;
			system("pause");
			system("cls");
			return;
		}
	}
	
}


