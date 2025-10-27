#include"manager.h"


Manager::Manager() {
	
}

Manager::Manager(string name, string pwd) {
	m_Name = name;
	m_Pwd = pwd;

	//初始化容器
	this->Initvector();

	ifstream ifs;
	ifs.open(COMPUTER_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件读取失败,请检查文件路径" << endl;
		ifs.close();
		return;
	}
	ComputerRoom com;
	while (ifs >> com.comId and ifs >> com.comMaxmum) {
		vCpt.push_back(com);
	}
	cout << "现有空闲机房：" << vCpt.size() << "间" << endl;
	ifs.close();
}

//检测id是否重复
bool Manager::checkRepeat(int Id, int type) {
	if (type == 1) {
		//学生
		for (vector<Student>::iterator it = vStu.begin(); it != vStu.end(); it++) {
			if (it->m_StuId == Id) {
				return true;//重复
			}
		}
	}
	else {
		for (vector<Teacher>::iterator it = vTch.begin(); it != vTch.end(); it++) {
			if (it->empId == Id) {
				return true;//重复
			}
		}
	}
	return false;
}

//初始化容器
void Manager::Initvector() {
	
	//读取学生文件信息
	ifstream ifs;
	ifs.open(STUDENT_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件读取失败,请检查文件路径" << endl;
		ifs.close();
		return;
	}
	vStu.clear();
	vTch.clear();
	Student s;
	while (ifs >> s.m_StuId and ifs >> s.m_Name and ifs >> s.m_Pwd) {
		vStu.push_back(s);
	}
	
	cout << "当前学生数量为：" << vStu.size() << endl;
	ifs.close();

	//读取教师文件信息
	ifs.open(TEACHER_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件读取失败,请检查文件路径" << endl;
		ifs.close();
		return;
	}
	Teacher t;
	while (ifs >> t.empId and ifs >> t.m_Name and ifs >> t.m_Pwd) {
		vTch.push_back(t);
	}
	
	cout << "当前教师数量为：" << vTch.size() << endl;
	ifs.close();

}

//管理员子菜单
void Manager::operMenu() {
	cout << "欢迎管理员：" << m_Name << "登录！" << endl;
	cout << "\t\t*******************************" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        1.添加账号           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        2.查看账号           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        3.查看机房信息       *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        4.清空预约           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*        0.注销登录           *" << endl;
	cout << "\t\t*                             *" << endl;
	cout << "\t\t*******************************" << endl;
}

//添加账号
void Manager::addPerson() {
	while (true) {
		string errorTip;
		string tip;
		string filename;
		//显示选择界面
		int choice = 0;
		cout << "1、学生代表" << endl;
		cout << "2、教    师" << endl;
		cout << "请选择你要添加的类型，或者按'0'回到主界面：" << endl;
		cin >> choice;
		// 根据选择 显示不同的属性进行添加  调用对应类的构造函数

		int id;
		if (choice == 1) {
			filename = STUDENT_FILE;
			errorTip = "学号已存在，请重新输入";
			tip = "请输入学号：";
		}
		else if (choice == 2) {
			filename = TEACHER_FILE;
			errorTip = "职工号已存在，请重新输入";
			tip = "请输入职工号：";
		}
		else if (choice == 0) {
			system("cls");
			break;
		}
		else {
			cout << "请输入正确序号！" << endl;
			system("pause");
			continue;
		}
		cout << tip;
		cin >> id;

		//检测id是否有重复
		bool isRepeat = checkRepeat(id, choice);
		if (isRepeat) {
			cout << errorTip << endl;
			system("pause");
			continue;
		}

		// 将对象信息写入对应类型的txt中
		ofstream ofs;
		ofs.open(filename, ios::out | ios::app);
		string name;

		string pwd;

		cout << "请输入姓名：";
		cin >> name;
		cout << "请输入密码：";
		cin >> pwd;

		// 输出提示添加成功
		ofs << id << " " << name << " " << pwd << endl;
		cout << "添加成功！" << endl;
		ofs.close();

		system("pause");
		system("cls");
		break;
	}
	//及时更新数据
	this->Initvector();
}

//打印函数
void printStu(Student& s) {
	cout << "学号:" << s.m_StuId << "\t姓名:" << s.m_Name << "\t密码：" << s.m_Pwd << endl;
}

void printTch(Teacher& t) {
	cout << "职工号:" << t.empId << "\t姓名:" << t.m_Name << "\t密码：" << t.m_Pwd << endl;
}

//查看账号
void Manager::showPerson() {
	while (true) {
		int choice = 0;
		cout << "请输入你要查看的类型" << endl;
		cout << "1、学生代表" << endl;
		cout << "2、教    师" << endl;
		cin >> choice;
		if (choice == 1) {
			if (vStu.size() == 0) {
				cout << "当前无学生信息，请重新选择" << endl;
				system("pause");
				system("cls");
				break;
			}
			cout << "所有学生的信息如下：" << endl;
			for_each(vStu.begin(), vStu.end(), printStu);
			
		}
		else if (choice == 2) {
			if (vTch.size() == 0) {
				cout << "当前无教师信息，请重新选择" << endl;
				system("pause");
				system("cls");
				break;
			}
			cout << "所有教师的信息如下：" << endl;
			for_each(vTch.begin(), vTch.end(), printTch);
		}
		else {
			cout << "请输入有效数字！" << endl;
			system("pause");
			continue;
		}
		system("pause");
		system("cls");
		return;
	}
	
}

//查看机房信息
void Manager::showComputer() {
	cout << "空闲机房信息如下：" << endl;
	for (vector<ComputerRoom>::iterator it = vCpt.begin(); it != vCpt.end(); it++) {
		cout << "机房号：" << it->comId << "\t最大容量：" << it->comMaxmum << endl;
	}
	system("pause");
	system("cls");
}

//清空预约
void Manager::cleanFile() {
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::trunc);
	ofs.clear();
	cout << "清空成功！" << endl;
	ofs.close();
	system("pause");
	system("cls");
}
