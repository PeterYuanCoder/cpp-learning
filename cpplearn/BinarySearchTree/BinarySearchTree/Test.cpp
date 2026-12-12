#define _CRT_SECURE_NO_WARNINGS
#include"BinarySearchTree.h"

int main()
{
    key::BSTree<int> a;
    a.Insert(5);
    a.Insert(3);
    a.Insert(8);
    a.InOrder();
    a.Erase(3);
    a.InOrder();

    keyvalue::BSTree<int, string> b;
    b.Insert(1, "one");
    b.Insert(2, "two");
    b.Insert(3, "three");
    b.InOrder();
    b.Erase(1);
    b.InOrder();
	return 0;
}