#pragma once
#include<iostream>
using namespace std;
namespace key
{

    template<class K>
    struct BSTNode
    {
        K _key;
        BSTNode<K>* _left;
        BSTNode<K>* _right;
        BSTNode(const K& key)
            :_key(key)
            , _left(nullptr)
            , _right(nullptr)
        {
        }
    };

    template<class K>
    class BSTree
    {
        typedef BSTNode<K> Node;
    public:
        //插入元素     循环版
        bool Insert(const K& key)
        {
            if (_root == nullptr)
            {
                _root = new Node(key);
                return true;
            }
            Node* parent = nullptr;
            Node* cur = _root;
            while (cur)
            {
                if (cur->_key < key)
                {
                    parent = cur;
                    cur = cur->_right;
                }
                else if (cur->_key > key)
                {
                    parent = cur;
                    cur = cur->_left;
                }
                else
                {
                    return false;
                }
            }
            cur = new Node(key);
            if (parent->_key < key)
            {
                parent->_right = cur;
            }
            else
            {
                parent->_left = cur;
            }
            return true;
        }

        bool InsertR(const K& key) {
            return _InsertR(_root, key);
        }
        //二叉搜索树的递归插入   R代表递归
        bool _InsertR(Node*& root, const K& key)
        {
            if (root == nullptr)
            {
                root = new Node(key);
                return true;
            }
            if (root->_key < key) return _InsertR(root->_right, key);
            if (root->_key > key) return _InsertR(root->_left, key);
            else return false;
        }

        //查找   循环版
        bool Find(const K& key)
        {
            Node* cur = _root;
            while (cur)
            {
                if (cur->_key < key)
                {
                    cur = cur->_right;
                }
                else if (cur->_key > key)
                {
                    cur = cur->_left;
                }
                else return true;
            }
            return false;
        }

        bool FindR(const K& key)
        {
            return _FindR(_root, key);
        }
        bool _FindR(Node* root, const K& key)
        {
            if (root == nullptr)
                return false;
            if (root->_key == key)
                return true;
            if (root->_key < key)
                return _FindR(root->_right, key);
            else
                return _FindR(root->_left, key);
        }


        //删除
        bool Erase(const K& key)
        {
            Node* parent = nullptr;
            Node* cur = _root;
            while (cur)
            {
                if (cur->_key < key)
                {
                    parent = cur;
                    cur = cur->_right;
                }
                else if (cur->_key > key)
                {
                    parent = cur;
                    cur = cur->_left;
                }
                else
                {
                    if (cur->_left == nullptr) 
                    { // 左为空
                        if (cur == _root) 
                        {
                            _root = cur->_right;
                        }
                        else 
                        {
                            if (cur == parent->_left)
                                parent->_left = cur->_right;
                            else
                                parent->_right = cur->_right;
                        }

                        delete cur;
                    }
                    else if (cur->_right == nullptr)   //右为空
                    {
                        if (cur == _root)
                            _root = cur->_left;
                        else
                        {
                            if (cur == parent->_left)
                                parent->_left = cur->_left;
                            else
                                parent->_right = cur->_left;
                        }
                        delete cur;
                    }
                    else        //两边都不为空   使用右子树的最小结点，或者左子树的最大结点来作为根结点
                    {
                        Node* replaceParent = cur;
                        Node* replace = cur->_right;
                        while (replace->_left)
                        {
                            replaceParent = replace;
                            replace = replace->_left;
                        }
                        std::swap(cur->_key, replace->_key);
                        if (replace == replaceParent->_left)
                        {
                            replaceParent->_left = replace->_right;
                        }
                        else
                        {
                            replaceParent->_right = replace->_right;
                        }
                        delete replace;
                    }
                    return true;
                }
            }
            return false;
        }

        void InOrder()
        {
            _InOrder(_root);
            cout << endl;
        }

        void _InOrder(Node* root)
        {
            if (root == nullptr)
            {
                return;
            }
            _InOrder(root->_left);
            cout << root->_key << " ";
            _InOrder(root->_right);
        }
    private:
        Node* _root = nullptr;
    };
}


namespace keyvalue {

#pragma once

    template<class K,class V>
    struct BSTreeNode {
        BSTreeNode<K,V>* _left;
        BSTreeNode<K, V>* _right;
        K _key;
        V _value;
        BSTreeNode(const K& key,const V& value)
            :_left(nullptr)
            , _right(nullptr)
            , _key(key)
            ,_value(value)
        {
        }
    };


    template<class K,class V>
    class BSTree {
        typedef BSTreeNode<K, V> Node;
    public:
        BSTree(){}
        BSTree(const BSTree& t)
        {
            _root = _Copy(t._root);
        }

        //t1=t3
        BSTree& operator=(BSTree t)
        {
            std::swap(_root, t._root);
            return *this;
        }
        ~BSTree()
        {
            _Destroy(_root);
            _root = nullptr;
        }
        bool Insert(const K& key,const V& value) 
        {
            if (_root == nullptr) 
            {
                _root = new Node(key, value);
                return true;
            }

            Node* parent = nullptr;
            Node* cur = _root;
            while (cur) {
                if (cur->_key < key) {
                    parent = cur;
                    cur = cur->_right;
                }
                else if (cur->_key > key) {
                    parent = cur;
                    cur = cur->_left;
                }
                else {
                    return false;
                }
            }

            cur = new Node(key,value);
            if (parent->_key < key) {
                parent->_right = cur;
            }
            else {
                parent->_left = cur;
            }

            return true;
        }

        bool InsertR(const K& key) {
            return _InsertR(_root, key);
        }

        bool _InsertR(Node*& root, const K& key,const V& value) {
            if (root == nullptr) {
                root = new Node(key,value);
                return true;
            }

            if (root->_key > key)
                return _InsertR(root->_left, key);
            if (root->_key < key)
                return _InsertR(root->_right, key);
            else
                return false;
        }

        Node* Find(const K& key)
        {
            Node* cur = _root;
            while (cur)
            {
                if (cur->_key > key)
                {
                    cur = cur->_left;
                }
                else if (cur->_key < key)
                {
                    cur = cur->_right;
                }
                else
                    return cur;
            }
            return nullptr;
        }

        bool Erase(const K& key) {
            Node* parent = nullptr;
            Node* cur = _root;
            while (cur) {
                if (cur->_key < key) {
                    parent = cur;
                    cur = cur->_right;
                }
                else if (cur->_key > key) {
                    parent = cur;
                    cur = cur->_left;
                }
                else {
                    // 准备删除
                    if (cur->_left == nullptr) { // 左为空
                        if (cur == _root) {
                            _root = cur->_right;
                        }
                        else {
                            if (cur == parent->_left)
                                parent->_left = cur->_right;
                            else
                                parent->_right = cur->_right;
                        }

                        delete cur;
                    }
                    else if (cur->_right == nullptr) { // 右为空
                        if (cur == _root) {
                            _root = cur->_left;
                        }
                        else {
                            if (cur == parent->_left)
                                parent->_left = cur->_left;
                            else
                                parent->_right = cur->_left;
                        }

                        delete cur;
                    }
                    else { // 左右均不为空
                        Node* replaceParent = cur;
                        Node* replace = cur->_right;
                        while (replace->_left) {
                            replaceParent = replace;
                            replace = replace->_left;
                        }

                        std::swap(cur->_key, replace->_key);
                        std::swap(cur->_value, replace->_value);
                        if (replace == replaceParent->_left) {
                            replaceParent->_left = replace->_right;
                        }
                        else {
                            replaceParent->_right = replace->_right;
                        }

                        delete replace;
                    }

                    return true;
                }
            }

            return false;
        }

        void InOrder() {
            _InOrder(_root);
            cout << endl;
        }

        void _InOrder(Node* root)
        {
            if (root == nullptr)
            {
                return;
            }
            _InOrder(root->_left);
            cout << root->_key << ":"<<root->_value<<" ";
            _InOrder(root->_right);
        }
    protected:
        void _Destroy(Node* root)
        {
            if (root == nullptr)
            {
                return;
            }
            _Destroy(root->_left);
            _Destroy(root->_right);
            delete root;
        }
        Node* _Copy(Node* root)
        {
            if (root == nullptr)
            {
                return nullptr;
            }
            Node* copy = new Node(root->_key, root->_value);
            copy->_left = _Copy(root->_left);
            copy->_right = _Copy(root->_right);
            return copy;
        }

    private:
        Node* _root = nullptr;
    };

}