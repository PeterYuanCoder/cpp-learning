#pragma once

template<class K, class V>
struct AVLTreeNode {
	// 需要parent指针，后续更新平衡因子可以看到
	pair<K, V> _kv;          //保存键值对
	AVLTreeNode<K, V>* _left;    //左孩子指针
	AVLTreeNode<K, V>* _right;    //右孩子指针
	AVLTreeNode<K, V>* _parent;    //父节点指针
	int _bf; // balance factor    平衡因子

	AVLTreeNode(const pair<K, V>& kv)
		:_kv(kv)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
		, _bf(0)
	{
	}
};

template<class K, class V>
class AVLTree
{
	typedef AVLTreeNode<K, V> Node;
public:
	bool Insert(const pair<K, V>& kv) {
		if (_root == nullptr) {
			_root = new Node(kv);
			return true;
		}

		//查找插入位置
		Node* parent = nullptr;
		Node* cur = _root;
		while (cur) {
			if (cur->_kv.first < key) {
				parent = cur;
				cur = cur->_right;
			}
			else if (cur->_kv.first > key) {
				parent = cur;
				cur = cur->_left;
			}
			else {
				return false;
			}
		}

		//挂断新节点
		cur = new Node(kv);
		if (parent->_kv.first < kv.first) {
			parent->_right = cur;
		}
		else {
			parent->_left = cur;
		}
		cur->_parent = parent;

		// 更新平衡因子
		while (parent) {
			if (cur == parent->_left) {
				parent->_bf -= 1;
			}
			else {
				parent->_bf += 1;
			}

			if (parent->_bf == 0) {
				break;
			}
			else if (parent->_bf == 1 || parent->_bf == -1) {
				// 继续往上更新
				cur = parent;
				parent = parent->_parent;
			}
			else if (parent->_bf == 2 || parent->_bf == -2) {
				// 旋转
				break;
			}
			else {
				assert(false);
			}
		}

		return true;
	}

	Node* Find(const K& key) {
		Node* cur = _root;
		while (cur) {
			if (cur->_key < key) {
				cur = cur->_right;
			}
			else if (cur->_key > key) {
				cur = cur->_left;
			}
			else {
				return cur;
			}
		}

		return nullptr;
	}



private:
	Node* _root = nullptr;
};
