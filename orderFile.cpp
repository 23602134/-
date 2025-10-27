#include"orderFile.h"


OrderFile::OrderFile() {
	ifstream ifs;
	ifs.open(ORDER_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件打开失败，请检查文件路径" << endl;
		ifs.close();
		return;
	}
	string date, interval, stuID;
	string stuNAME, roomID, status;

	

	while (ifs >> date and ifs >> interval and ifs >> stuID and
		ifs >> stuNAME and ifs >> roomID and ifs >> status)
	{
		//测试
		/*cout << date << " " << interval << endl;*/

		map<string, string> m;
		
		string key;
		string value;

		int pos = date.find(":");
		if (pos != -1) {
			key = date.substr(0, pos);
			value = date.substr(pos+1,date.size()-pos);
			m.insert(make_pair(key, value));
		}
			
		pos = interval.find(":");
		if (pos != -1) {
			key = interval.substr(0, pos);
			value = interval.substr(pos + 1, interval.size() - pos);
			m.insert(make_pair(key, value));
		}

		pos = stuID.find(":");
		if (pos != -1) {
			key = stuID.substr(0, pos);
			value = stuID.substr(pos + 1, stuID.size() - pos);
			m.insert(make_pair(key, value));
		}
		
		pos = stuNAME.find(":");
		if (pos != -1) {
			key = stuNAME.substr(0, pos);
			value = stuNAME.substr(pos + 1, stuNAME.size() - pos);
			m.insert(make_pair(key, value));
		}
		
		pos = roomID.find(":");
		if (pos != -1) {
			key = roomID.substr(0, pos);
			value = roomID.substr(pos + 1, roomID.size() - pos);
			m.insert(make_pair(key, value));
		}
		
		pos = status.find(":");
		if (pos != -1) {
			key = status.substr(0, pos);
			value = status.substr(pos + 1, status.size() - pos);
			m.insert(make_pair(key, value));
		}

		this->m_Orderdata.insert(make_pair(this->m_size, m));
		this->m_size++;
	}

	//测试成功
	/*for (map<int, map<string, string>>::iterator it = this->m_Orderdata.begin(); it != this->m_Orderdata.end(); it++) {
		cout << "第" << it->first + 1 << "条：";
		for (map<string, string>::iterator mit = it->second.begin(); mit != it->second.end(); mit++) {
			cout << mit->first << ":" << mit->second << " ";
		}
		cout << endl;
	}*/
}

//更新预约记录
void OrderFile::updataOrder() {
	if (this->m_size == 0) {
		return;
	}
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::out | ios::trunc);
	
	for (int i = 0; i < this->m_size; i++) {
		ofs << "date:" << this->m_Orderdata[i]["date"] << " ";
		ofs << "interval:" << this->m_Orderdata[i]["interval"] << " ";
		ofs << "stuID:" << this->m_Orderdata[i]["stuID"] << " ";
		ofs << "stuNAME:" << this->m_Orderdata[i]["stuNAME"] << " ";
		ofs << "roomID:" << this->m_Orderdata[i]["roomID"] << " ";
		ofs << "status:" << this->m_Orderdata[i]["status"] << endl;
	}
	ofs.close();
}
