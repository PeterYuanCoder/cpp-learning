#define _CRT_SECURE_NO_WARNINGS
#include<set>
#include<map>
#include<iostream>
using namespace std;

//map和set都是关联式容器

void test_set1() {
	set<int> s1;
	s1.insert(4);
	s1.insert(14);
	s1.insert(-4);
	s1.insert(3);
	s1.insert(15);
	s1.insert(22);
	s1.insert(4);
	for (auto e : s1) {
		cout << e << " ";
	}
	cout << endl;

	// vs2008 有bug，支持修改
	set<int>::iterator it = s1.begin();
	while (it != s1.end()) {
		// *it += 1; // 不支持修改
		++it;      //迭代器的移动
	}
	cout << endl;

	int x;
	cin >> x;
	/*auto it1 = s1.find(x);
	if (it1 != s1.end()) {
		s1.erase(it1);
	}*/
	// 等价于
	s1.erase(x);

	for (auto e : s1) {
		cout << e << " ";
	}
	cout << endl;

	if (s1.count(3)) {
		cout << "3在" << endl;
	}
}

void test_set2() {
	set<int> s1;
	s1.insert(4);
	s1.insert(2);
	s1.insert(6);
	s1.insert(7);
	s1.insert(9);
	s1.insert(10);

	s1.insert({ 3,4,2,4,2,1 });

	for (auto e : s1) {
		cout << e << " ";
	}
	cout << endl;

	// 删除[2,7]
	// 删除[3,8]
	// >=2，左闭区间位置
	auto it1 = s1.lower_bound(2);
	// > 7  右开区间位置
	auto it2 = s1.upper_bound(7);
	s1.erase(it1, it2);
	for (auto e : s1) {
		cout << e << " ";
	}
	cout << endl;

	set<int> s2 = { 3,4,2,4,2,1 };
	for (auto e : s2) {
		cout << e << " ";
	}
	cout << endl;

	set<string> strset = { "sort", "insert", "add" };
	// 遍历string比较ascll码大小顺序遍历的
	for (auto& e : strset)
	{
		cout << e << " ";
	}
	cout << endl;

	auto pos1 = find(s1.begin(), s1.end(), 3); // O(N)     <algorithm>算法
	auto pos2 = s1.find(3); // O(logN)       set的成员函数
}

void test_set3() {
	// 相比set不同的是，multiset是排序，但是不去重
	multiset<int> s = { 2,2,7,2,4,8,4,2,4,9 };
	auto it = s.begin();
	while (it != s.end())
	{
		cout << *it << " ";
		++it;
	}
	cout << endl;

	// 相比set不同的是，x可能会存在多个，find查找中序的第一个
	int x;
	cin >> x;
	auto pos = s.find(x);
	while (pos != s.end() && *pos == x)
	{
		cout << *pos << " ";
		++pos;
	}
	cout << endl;
	// 相比set不同的是，count会返回x的实际个数
	cout << s.count(x) << endl;
	// 相比set不同的是，erase给值时会删除所有的x
	s.erase(x);
	for (auto e : s)
	{
		cout << e << " ";
	}
	cout << endl;
}

void test_map1() {
	map<string, string> dict;
	dict.insert(pair<string, string>("sort", "排序"));
	dict.insert(pair<string, string>("insert", "插入"));
	dict.insert({ "string", "字符串" });
	pair<string, string> kv1 = { "string", "字符串" };
	for (auto& kv : dict)
	{
		cout << kv.first << ":" << kv.second << endl;
	}
	cout << endl;

	map<string, string>::iterator it = dict.begin();
	while (it != dict.end()) {
		//cout << (*it).first <<":" << (*it).second<< endl;
		cout << it->first << ":" << it->second << endl;
		//it->first = "x"; // 不能修改key
		it->second = "x"; // 可以修改value

		++it;
	}
	cout << endl;

	string arr[] = { "苹果", "西瓜", "苹果", "西瓜", "苹果", "苹果", "西瓜", "苹果", "香蕉", "苹果", "香蕉" };
	map<string, int> countMap;
	for (auto& str : arr) {
		/*auto it = countMap.find(str);
		if (it == countMap.end()) {
			countMap.insert({str, 1});
		}
		else {
			it->second++;
		}*/
		countMap[str]++;
	}

	for (auto& kv : countMap)
	{
		cout << kv.first << ":" << kv.second << endl;
	}
	cout << endl;
}

int main() {

	//test_set1();
	//test_set2();
	//test_set3();
	test_map1();

	return 0;
}