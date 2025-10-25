#include <forward_list>
#include "ForwardList.h"
#include <stack>
#include "Stack.h"

int main()
{
	Stack<int, std::forward_list<int>> l;
	l.push(1);
	l.push(2);
	l.push(3);
	l.push(4);
	
	std::cout << l.top() << std::endl;

	auto l2 = l;
	std::cout << l2.top() << std::endl;

	Stack<int, std::forward_list<int>> l3;
	l3 = l;

	while (!l3.empty()) {
		std::cout << l3.top() << ' ';
		l3.pop();
	}
}