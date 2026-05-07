#pragma once
template <typename K>
class tnode {
public:
	K key;
	tnode<K>* parent;
	tnode<K>* left;
	tnode<K>* right;
	bool is_head;

	tnode() {
		this->is_head = false;
	}
};
