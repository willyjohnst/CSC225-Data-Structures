#include <iostream>
#include <conio.h>
#include <windows.h>

struct Node {
	int data;
	Node* next;
};

//Inserts a node into a list, ordered by value, from lowest to highest
void insertLowtoHigh(struct Node** head, int key) {
	Node* newNode = new Node;
	newNode->data = key;
	newNode->next = NULL;

	// If node is inserted at the front (list empty or smallest element)
	if (!*head || (*head)->data >= key) {
		newNode->next = *head;
		*head = newNode;
		return;
	}

	// Searches through the list until it finds where the NEXT element ISNT NULL and is smaller than the key
	Node* tempNode = *head;
	while (tempNode->next != NULL && tempNode->next->data < key) {
		tempNode = tempNode->next;
	}

	// Insert the new node after the found node
	newNode->next = tempNode->next;
	tempNode->next = newNode;
}


//Prints out the nodes in the list using cout
void displayList(Node* node) {
	while (node != nullptr) {
		std::cout << node->data << "-->";
		node = node->next;
	}
	std::cout << "NULL" << std::endl;
}

bool searchList(Node* head, int key)
{
	Node* tempNode = head;
	while (tempNode != NULL) {
		if (tempNode->data == key) return true;
		tempNode = tempNode->next;
	}

	return false;
}

//Deletes the first node in the linked list
Node* deleteFirstNode(struct Node** head) {
	if (*head == NULL) {
		std::cout << "0 elements in the list, cannot delete a node" << std::endl;
		return NULL;
	}

	//Move head to next node
	Node* tempNode = *head;
	*head = (*head)->next;
	delete tempNode;
	return *head;
}

void deleteEndNode(Node** head) {
	// List is empty
	if ((*head) == NULL) {
		std::cout << "0 elements in the list, cannot delete a node" << std::endl;
		return;
	}
	// List has 1 element only
	if ((*head)->next == NULL) {
		delete(*head);
		(*head) = NULL;
		return;
	}

	// case 3: List has more than 1 element
	Node* tempNode = *head;
	// traverses to the second last element
	while (tempNode->next->next != NULL) {
		tempNode = tempNode->next;
	}

	delete(tempNode->next); // deletes last element
	tempNode->next = NULL; // sets second last element equal to null
}

// Deletes a node in the list by finding a key
Node* deleteNodeByKey(Node** head, int key) {
	Node* tempNode = *head;
	Node* prevNode = NULL;


	// List is empty
	if (tempNode == NULL) {
		std::cout << "0 elements in the list, cannot delete " << key << std::endl;
		return NULL;
	}

	// First element is deleted one
	if (tempNode->data == key) {
		(*head) = tempNode->next;
		delete(tempNode);
		return (*head);
	}

	// Deleting a node in the middle or end of the list
	// Search for the node to be deleted and keep track of the previous node
	while (tempNode != NULL && tempNode->data != key) {
		prevNode = tempNode;
		tempNode = tempNode->next;
	}

	// If the key was not found in the list
	if (tempNode == NULL) {
		std::cout << "Cannot find elemet to be deleted" << std::endl;
		return *head;
	}

	prevNode->next = tempNode->next;
	delete(tempNode);

	return (*head);
} 

int main()
{
	int input = 0;
	Node* head = nullptr;
	std::cout << "Press 1 to: Insert a node into a linked list in increasing order:" << std::endl;
	std::cout << "Press 2 to: Delete a node from a linked list" << std::endl;
	std::cout << "Press 3 to: Search a node according to its key" << std::endl;
	std::cout << "Press 4 to: Display a linked list" << std::endl;
	std::cout << "Press Esc + any key to exit" << std::endl;

	while (input != 27)
	{
		input = _getch();

		if (input == 49) {
			std::cout << std::endl << "Enter the value to insert into the linked list: ";
			std::cin >> input;
			insertLowtoHigh(&head, input);
		}
		else if (input == 50) {
			std::cout << "Press 1 to: Delete the first node" << std::endl;
			std::cout << "Press 2 to:Delete a node from the end" << std::endl;
			std::cout << "Press 3 to:Delete a node based on its key" << std::endl;
			input = _getch();
			if (input == 49) {
				deleteFirstNode(&head);
			}
			else if (input == 50) {
				deleteEndNode(&head);
			}
			else if (input == 51) {
				std::cout << "Enter the value to be deleted. Once done click enter: ";
				std:: cin >> input;

				deleteNodeByKey(&head, input);
			}
		}
		else if (input == 51) { // Finds if the key is in the list
			std::cout << "Enter the key you wish to search for: ";
			std::cin >> input;
			if (searchList(head, input)) std::cout << input << " is present in the list." << std::endl;
			else std::cout << input << " is not present in the list." << std::endl;
		}
		else if (input == 52) {
			displayList(head);
		}
	}
}