#pragma once

#include <iostream>

// Incomplete singly linked list implementation
template<typename T>
class ForwardList
{
private:
	struct Node
	{
		T val;
		Node* next{};
	};
public:
	ForwardList();
	ForwardList(const ForwardList& other);
	ForwardList& operator=(const ForwardList& other);
	~ForwardList();

	void push_front(const T& val);
	void pop_front();

	T& front();
	const T& front() const;

	void clear();

	bool empty() const;
	std::size_t size() const;
private:
	Node* m_Root{};
	std::size_t m_Size{};
};

template<typename T>
inline ForwardList<T>::ForwardList() = default;

template<typename T>
inline ForwardList<T>::ForwardList(const ForwardList& other)
{
	if (other.empty())
		return;

	m_Root = new Node{ other.front() };

	using NodePtr = Node*;

	for (NodePtr walker{ other.m_Root->next }, dest{ m_Root };
		walker;
		walker = walker->next, dest = dest->next )
		dest->next = new Node{ walker->val };

	m_Size = other.size();
}

template<typename T>
inline ForwardList<T>& ForwardList<T>::operator=(const ForwardList& other)
{
	std::destroy_at(this); // this->~ForwardList();
	std::construct_at(this, other); // new (this) ForwardList(other);
	return *this;
}

template<typename T>
inline ForwardList<T>::~ForwardList()
{
	clear();
}

template<typename T>
inline void ForwardList<T>::push_front(const T& val)
{
	m_Root = new Node{ val, m_Root };
	++m_Size;
}

template<typename T>
inline void ForwardList<T>::pop_front()
{
	auto old_root{ m_Root };
	m_Root = old_root->next;
	delete old_root;
	// ^^^ or delete std::exchange(m_Root, m_Root->next);
	--m_Size;
}

template<typename T>
inline T& ForwardList<T>::front()
{
	return m_Root->val;
}

template<typename T>
inline const T& ForwardList<T>::front() const
{
	return m_Root->val;
}

template<typename T>
void ForwardList<T>::clear()
{
	while (!empty())
		pop_front();
}

template<typename T>
inline bool ForwardList<T>::empty() const
{
	return size() == 0;
}

template<typename T>
inline std::size_t ForwardList<T>::size() const
{
	return m_Size;
}
