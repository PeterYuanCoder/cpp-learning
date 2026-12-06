#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<string>
using namespace std;


//                使用virtual虚继承的方式可以防止菱形继承
//class Person
//{
//public:
//	Person(const char* name="张三")
//		:_name(name)
//	{ }
//
//protected:
//	string _name;
//};
//
//class Student : virtual public Person
//{
//public:
//	Student(const char* name,int num)
//		:Person(name)
//		,_num(num)
//	{ }
//protected:
//	int _num;  //学号
//};
//
//class Teacher : virtual public Person
//{
//public:
//	Teacher(const char* name, int id)
//		:Person(name)
//		, _id(id)
//	{}
//protected:
//	int _id; // 职工编号
//};
//
////不要去玩菱形继承
//class Assistant : public Student, public Teacher
//{
//public:
//	/*Assistant(const char* name1, const char* name2, const char* name3)
//		: Person(name3)
//		, Student(name1, 1)
//		, Teacher(name2, 2)
//		, _majorCourse("C++")
//	{}*/
//
//	Assistant(const char* name)
//		: Person(name)
//		, Student("", 1)
//		, Teacher("", 2)
//		, _majorCourse("C++")
//	{}
//
//protected:
//	string _majorCourse; // 主修课程
//};



//class Base1 { public: int _b1; };
//class Base2 { public: int _b2; };
//class Derive : public Base1, public Base2 { public: int _d; };
//
////写在最前面的基类，它的指针和派生类原始首地址相同；后面的基类指针会偏移。
//int main()
//{
//	Derive d;
//	Base1* p1 = &d;
//	Base2* p2 = &d;
//	Derive* p3 = &d;
//	//p3和p1的地址是相等的，如果交换p2和p1的位置的话，那么p2和p3的地址就是相等的
//	return 0;
//}


class Person
{
public:
	virtual void BuyTicket()
	{
		cout << "买票->全价" << endl;
	}
};

class Student : public Person
{
public:
	//重写基类的虚函数
	virtual void BuyTicket()
	{
		cout << "买票->打折" << endl;
	}
	void BuyTicket()
	{
		cout << "买票->打折" << endl;
	}
};

class Soldier :public Person
{
public:
	virtual void BuyTicket()
	{
		cout << "买票->优先->打折" << endl;
	}
};

int main()
{
	Student s1;

	return 0;
}