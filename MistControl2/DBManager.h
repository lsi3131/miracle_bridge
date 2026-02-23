#pragma once

class DBManager
{
private:
	static DBManager instance;
private:
	DBManager(){}
public:
	static DBManager& GetInstance();
	void Init();
	void Connect();
	
};