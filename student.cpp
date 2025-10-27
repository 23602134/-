#include"student.h"

Student::Student() {

}

Student::Student(int id, string name, string pwd) {
	m_StuId = id;
	m_Name = name;
	m_Pwd = pwd;

	//加载电脑房信息，以便在后期显示
	ifstream ifs;
	ifs.open(COMPUTER_FILE, ios::in);
	if (!ifs.is_open())
	{
		cout << "文件打开失败，请检查文件路径！" << endl;
		system("pause");
		system("cls");
		return;
	}
	ComputerRoom com;
	while (ifs >> com.comId and ifs >> com.comMaxmum) {
		vCom.push_back(com);
	}
	ifs.close();
	

}

void Student::operMenu() {
	cout << "欢迎学生代表：" << m_Name << "登录！" << endl;
	cout << "\t\t*******************************" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        1.申请预约           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        2.查看我的预约       *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        3.查看所有预约       *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        4.取消预约           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        0.注销登录           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*******************************" << endl;
}

//申请预约
void Student::applyOrder() {
	cout << "机房开放时间为周一至周五" << endl;
	cout << "请输入申请预约的时间：" << endl;
	cout << "1、周一" << endl;
	cout << "2、周二" << endl;
	cout << "3、周三" << endl;
	cout << "4、周四" << endl;
	cout << "5、周五" << endl;
	int date = 0;
	int interval = 0;
	int room = 0;
	while (true) {
		cin >> date;
		if (date >= 1 and date <= 5) {
			break;
		}
		cout << "请输入有效日期!" << endl;
	}
	cout << "请输入预约时间段：" << endl;
	cout << "1、上午" << endl;
	cout << "2、下午" << endl;
	while (true) {
		cin >> interval;
		if (interval >= 1 and interval <= 2) {
			break;
		}
		cout << "请输入有效时间段!" << endl;
	}
	
	cout << "请选择机房：" << endl;
	for (int i = 0; i < 3; i++) {
		cout << vCom[i].comId << "号机房," << "容量" << vCom[i].comMaxmum << endl;
	}

	while (true) {
		cin >> room;
		if (room >= 1 and room <= 3) {
			break;
		}
		cout << "请输入有效机房号!" << endl;
	}

	cout << "预约成功，审核中!" << endl;

	//写入信息
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::out | ios::app);
	if (!ofs.is_open())
	{
		cout << "文件打开失败，请检查文件路径！" << endl;
		system("pause");
		system("cls");
		return;
	}
	ofs << "date:" << date << " ";
	ofs << "interval:" << interval << " ";
	ofs << "stuID:" << this->m_StuId << " ";
	ofs << "stuNAME:" << this->m_Name << " ";
	ofs << "roomID:" << room << " ";
	ofs << "status:" << 1 << endl;

	ofs.close();
	system("pause");
	system("cls");
	
}

//查看个人预约
void Student::showMyOrder() {
	OrderFile of;
	if (of.m_size == 0) {
		cout << "当前无您的预约信息" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < of.m_size; i++) {
		if (atoi((of.m_Orderdata[i]["stuID"]).c_str()) == this->m_StuId) {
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
	}
	system("pause");
	system("cls");
}

ostream& operator<<(ostream& cout, map<string, string> &m) {
	for (map<string, string>::iterator it = m.begin(); it != m.end(); it++) {
		cout << it->first << ":" << it->second << " ";
	}
	return cout;
}

//查看所有预约
void Student::showAllOrder() {
	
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
			cout << "预约失败，审核未通过" << endl;
		}
	}
	system("pause");
	system("cls");
}

//取消预约
void Student::cancelOrder() {
	OrderFile of;
	if (of.m_size == 0) {
		cout << "无预约记录" << endl;
		system("pause");
		system("cls");
		return;
	}
	vector<int> v;
	int index = 1;//用于解决下标与输入不对称的问题
	int count = 0;//用于记录是否有可取消的预约
	for (int i = 0; i < of.m_size; i++) {
		if (atoi(of.m_Orderdata[i]["stuID"].c_str()) == this->m_StuId) {
			if (of.m_Orderdata[i]["status"] == "1" or of.m_Orderdata[i]["status"] == "2") {
				v.push_back(i);//记录合规的记录对应的序号
				cout << index++ << "、";//表示记录前的序号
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
				count++;
			}
		}
	}
	if (count == 0) {
		cout << "当前无可审核的预约" << endl;
		system("pause");
		system("cls");
		return;
	}
	system("pause");
	cout << "“审核中”或“预约成功”的记录可以取消，按0返回" << endl;
	cout << "请输入你要取消的记录序号:";
	int select = 0;
	cin >> select;
	while (true) {
		if (select >= 0 and select <= index) {
			if (select == 0) {
				break;
			}
			else {
				//输入的数相当于记录中index
				of.m_Orderdata[v[select - 1]]["status"] = "0";
				of.updataOrder();//更新status值
				cout << "已取消预约" << endl;
				break;
			}
		}
		cout << "输入有误，请重新输入！" << endl;
	}
	system("pause");
	system("cls");
}

