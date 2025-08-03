#include <iostream>
#include <vector>
#include <string>

using namespace std;
const int MAXSIZE = 100;

int Stack[MAXSIZE];
int top = -1;

int peek() {
	return Stack[top];
}

bool isempty() {
	if (top == -1) {
		return true;
	}
	else {
		return false;
	}
}

bool isFull() {
	return top == MAXSIZE - 1;
}

void push(int data) {
	if (!isFull()) {
		top = top + 1;
		Stack[top] = data;
		return;
	}
	else {
		std::cout << "Couldn't insert data, stack is full";
	}
}


int pop() {
	int data;
	if (!isempty()) {
		data = Stack[top];
		top = top - 1;
		return data;
	}
	else {
		std::cout << "Couldn't pop data, stack is empty" << std::endl;
	}
}

void evaluate(char sign) {
	if (isempty()) {
		cout << "Invalid operation " << sign << endl;
		return;
	}
	int operand1 = pop();
	if (isempty()) {
		cout << "Invalid operator " << sign << " will be ignored." << endl;
		push(operand1);
		return;
	}
	int operand2 = pop();

	if (toascii(sign) == 42) { // 42 (*) multiplication
		operand1 *= operand2;
		push(operand1 );
	}
	else if (toascii(sign) == 43) { // 43 (+) addition
		operand1 += operand2;
		push(operand1);
	}
	else if (toascii(sign) == 45) { // 45 (-) divison
		operand1 = operand2 - operand1;
		push(operand1);
	}
	else if (toascii(sign) == 47) { // 47 (/) divison
		operand1 = operand2 / operand1;
		push(operand1);
	}
}

void evaulateString(string input) {
	getline(cin, input);
	string holderString = "";
	for (int i = 0; i <= size(input); i++) {
		if (isdigit(input[i])) {
			holderString += input[i];
		}
		else {
			if (holderString != "") {
				push(stoi(holderString));
				holderString = "";
			}
			if (toascii(input[i]) >= 42 && toascii(input[i]) <= 47) {
				evaluate(input[i]);
			}
		}
	}
}

int main()
{
	string input;
	evaulateString(input);

	int temp;
	while (!isempty()) {
		temp = pop();
		cout << temp << " ";
	}
}

if (tempNode->data < data) {
	push(head, data);
	return head;
}