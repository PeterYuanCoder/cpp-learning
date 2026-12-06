#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
using namespace std;


//                使用virtual虚继承的方式可以防止菱形继承
class Person
{
public:
	Person(const char* name="张三")
		:_name(name)
	{ }

protected:
	string _name;
};

class Student : virtual public Person
{
public:
	Student(const char* name,int num)
		:Person(name)
		,_num(num)
	{ }
protected:
	int _num;  //学号
};

class Teacher : virtual public Person
{
public:
	Teacher(const char* name, int id)
		:Person(name)
		, _id(id)
	{}
protected:
	int _id; // 职工编号
};

//不要去玩菱形继承
class Assistant : public Student, public Teacher
{
public:
	/*Assistant(const char* name1, const char* name2, const char* name3)
		: Person(name3)
		, Student(name1, 1)
		, Teacher(name2, 2)
		, _majorCourse("C++")
	{}*/

	Assistant(const char* name)
		: Person(name)
		, Student("", 1)
		, Teacher("", 2)
		, _majorCourse("C++")
	{}

protected:
	string _majorCourse; // 主修课程
};


