#pragma once

template<typename T, typename Cont >
class Stack
{
public:
	void push(const T& val) { cont.push_front(val); }
	void pop() { cont.pop_front(); }

	T& top() { return cont.front(); }
	const T& top() const { return cont.front(); }

	void clear() { cont.clear(); }

	bool empty() const { return cont.empty(); }
	auto size() const { return cont.size(); }

private:
	Cont cont;
};