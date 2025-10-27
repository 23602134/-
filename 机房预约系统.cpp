#include<iostream>
#include<fstream>
#include"identity.h"
#include"globalFile.h"
#include"student.h"
#include"teacher.h"
#include"manager.h"

using namespace std;

//管理员子菜单
void managerMenu(Identity* &manager) {
	while (true) {

		manager->operMenu();

		//强转为特有类
		Manager* man = (Manager*)manager;

		int select = 0;
		cout << "请选择你要执行的功能:";
		cin >> select;
	
		if (select == 1) {
			man->addPerson();
		}
		else if (select == 2) {
			man->showPerson();
		}
		else if (select == 3) {
			man->showComputer();
		}
		else if (select == 4) {
			man->cleanFile();
		}
		else if (select == 0) {
			delete man;
			cout << "注销登录成功！" << endl;
			system("pause");
			system("cls");
			return;
		}
		else {
			cout << "输入有误，请重新输入！" << endl;
			system("pause");
		}
	}
}

//学生子菜单
void studentMenu(Identity*& student) {
	
	while (true) {
		student->operMenu();

		Student* stu = (Student*)student;

		int choice = 0;

		cout << "请选择你要执行的功能:";
		cin >> choice;
		if (choice == 1) {
			stu->applyOrder();
		}
		else if (choice == 2) {
			stu->showMyOrder();
		}
		else if (choice == 3) {
			stu->showAllOrder();
		}
		else if (choice == 4) {
			stu->cancelOrder();
		}
		else if (choice == 0) {
			system("cls");
			return;
		}
		else {
			cout << "请输入有效数字！" << endl;
			continue;
		}
	}
}

//教师子菜单
void TeacherMenu(Identity*& teacher) {
	while (true) {
		Teacher* tch = (Teacher*)teacher;
		tch->operMenu();
		cout << "请选择你要执行的功能:";
		int select = 0;
		cin >> select;
		if (select == 1) {//查看所有预约
			tch->showAllOrder();
		}
		else if (select == 2) {//审核预约
			tch->validOrder();
		}
		else if (select == 0) {//注销登录
			delete tch;
			cout << "注销登录成功！" << endl;
			system("pause");
			system("cls");
			return;
		}
		else {
			cout << "请输入有效数字" << endl;
			continue;
		}
	}
}

//登录功能函数
void Login(string fileName, int type) {
	//设置一个基类指针以便后续创建子类对象
	Identity* Person = NULL;

	ifstream ifs(fileName, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		ifs.close();
		return;
	}

	int id;
	string name;
	string pwd;

	if (type == 1) {
		cout << "请输入你的学号： ";
		cin >> id;
	}
	else if (type == 2) {
		cout << "请输入你的职工号： ";
		cin >> id;
	}
	else if (type == 0) {
		return;
	}
	
	cout << "请输入用户名： ";
	cin >> name;
	cout << "请输入密码： ";
	cin >> pwd;

	//分类验证
	if (type == 1) {
		//学生登录验证
		int c_id;
		string c_name;
		string c_pwd;
		while (ifs >> c_id && ifs >> c_name && ifs >> c_pwd) {
			
			//测试
			//cout << c_id << " " << c_name << " " << c_pwd << endl;

			if (c_id == id && c_name == name && c_pwd == pwd) {
				cout << "验证登录成功！" << endl;
				system("pause");
				system("cls");
				Person = new Student(c_id, c_name, c_pwd);
				//学生选项界面
				studentMenu(Person);
				return;
			}
		}
	}
	else if (type == 2) {
		//教师登录验证
		int c_id;
		string c_name;
		string c_pwd;
		while (ifs >> c_id && ifs >> c_name && ifs >> c_pwd) {
			if (c_id == id && c_name == name && c_pwd == pwd) {
				cout << "验证登录成功！" << endl;
				system("pause");
				system("cls");
				Person = new Teacher(c_id, c_name, c_pwd);
				//教师选项界面
				TeacherMenu(Person);
				return;
			}
		}
	}
	else if(type == 3) {
		//管理员登录验证
		string c_name;
		string c_pwd;
		while (ifs >> c_name && ifs >> c_pwd) {
			if (c_name == name && c_pwd == pwd) {
				cout << "验证登录成功！" << endl;
				system("pause");
				system("cls");
				Person = new Manager(c_name, c_pwd);
				//管理员选项界面
				managerMenu(Person);
				return;
			}
		}
	}

	cout << "登录验证失败" << endl;
	system("pause");
	system("cls");

}


int main() {
	int select = 0;

	while (true)
	{
		cout << "*************************************欢迎来到机房预约系统*************************************" << endl;
		cout << endl;
		cout << "\t\t**********************************************************" << endl;
		cout << "\t\t|                                                        |" << endl;
		cout << "\t\t|                        1.学生代表                      |" << endl;
		cout << "\t\t|                                                        |" << endl;
		cout << "\t\t|                        2.老    师                      |" << endl;
		cout << "\t\t|                                                        |" << endl;
		cout << "\t\t|                        3.管 理 员                      |" << endl;
		cout << "\t\t|                                                        |" << endl;
		cout << "\t\t|                        0.退    出                      |" << endl;
		cout << "\t\t|                                                        |" << endl;
		cout << "\t\t**********************************************************" << endl;
		cout << endl << "请输入你的身份或按0退出：" << endl;
		cin >> select;
		switch (select)
		{
		case 1://学生
			Login(STUDENT_FILE, 1);
			break;
		case 2://老师
			Login(TEACHER_FILE, 2);
			break;
		case 3://管理员
			Login(MANAGER_FILE, 3);
			break;
		case 0://退出
			cout << "欢迎下次使用！" << endl;
			exit(0);
			break;
		default:
			cout << "输入有误，请重新选择！" << endl;
			system("pause");
			system("cls");
			break;
		}
		
	}

}

	