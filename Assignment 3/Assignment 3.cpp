#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

struct nodeDouble {
	int data;
	nodeDouble* next;
	nodeDouble* prev;
};

struct nodeCircle {
	int data;
	nodeCircle* next;
};

void pushDouble(nodeDouble** head, int data) {
	// Create a new nodeDouble
	nodeDouble* newNode = new nodeDouble;
	newNode->data = data;
	newNode->prev = nullptr;  // This will be the first node, so prev is nullptr
	newNode->next = *head;    // New node's next will point to the current head

	// If the list is not empty, update the current head's previous pointer
	if (*head) {
		(*head)->prev = newNode;
	}

	// Update the head to point to the new node
	*head = newNode;
	std::cout << "Inserted " << data << " to front of doubly linked list." << std::endl;
}


void attachDouble(nodeDouble** head, int data) {
	nodeDouble* newNode = new nodeDouble;
	newNode->data = data;
	newNode->next = NULL;

	// if the list is empty
	if (!*head) {
		newNode->prev = NULL;
		*head = newNode;
		std::cout << "List was empty pushed new Node onto the front" << std::endl;
		return;
	}

	// if the list is not empty, attach at end
	nodeDouble* tempNode = *head; // copy of the head, doesn't affect the head
	while (tempNode->next != NULL) tempNode = tempNode->next; // traverses to the last node of the list

	tempNode->next = newNode;
	newNode->prev = tempNode;
	std::cout << "Inserted " << data << " to end of linked list." << std::endl;
}

// insert a new node into the middle of a doublly linked list
void insertDouble(nodeDouble** prevNode, int data) {
	// if the list is empty
	if (!*prevNode) {
		pushDouble(prevNode, data); // adds to the front of the list
		std::cout << "List was empty, pushed node onto front";
		return;
	}

	//creating a new node to be inserted
	nodeDouble* newNode = new nodeDouble;
	newNode->data = data;
	newNode->prev = *prevNode;
	newNode->next = (*prevNode)->next;

	// if it is the last element in the list
	if (!(*prevNode)->next) {
		(*prevNode)->next = newNode;
		std::cout << "Attached element to the end of the list" << std::endl;
		return;
	}

	// inserting into the middle of the list
	(*prevNode)->next->prev = newNode;
	(*prevNode)->next = newNode;
	std::cout << "Inserted element into the list" << std::endl;
}

bool searchListDouble(nodeDouble* head, int key)
{
	nodeDouble* tempNode = head;
	while (tempNode != NULL) {
		if (tempNode->data == key) return true;
		tempNode = tempNode->next;
	}

	return false;
}

void displayListDouble(nodeDouble* head) {
	nodeDouble* tempNode = head;
	while (tempNode) {
		std::cout << tempNode->data << "-->";
		tempNode = tempNode->next;
	}
	std::cout << "nullptr" << std::endl;
}

void deleteFirstNodeDouble(nodeDouble** head) {
	// list is empty
	if (!(*head)) {
		std::cout << "Error: cannot delete first node of doubly linked list. List is empty" << std::endl;
		return;
	}

	// list has 1 element
	nodeDouble* tempNode = (*head);
	if (!(*head)->next) {
		delete(tempNode);
		(*head) = NULL;
		std::cout << "Deleted the only node in the list." << std::endl;
		return;
	}
	// list has more than 1 element
	(*head) = (*head)->next;
	(*head)->prev = NULL;
	std::cout << "Deleted the first node." << std::endl;
	delete(tempNode);
}

void deleteEndNodeDouble(nodeDouble** head) {
	// list is empty
	if (!(*head)) {
		std::cout << "Error: cannot delete last node of doubly linked list. List is empty" << std::endl;
		return;
	}

	nodeDouble* tempNode = (*head);

	// list has 1 element
	if (!(*head)->next) {
		std::cout << "Deleted the only node in the list." << std::endl;
		delete(tempNode);
		(*head) = NULL;
		return;
	}

	//list has more than 1 element
	while (tempNode->next) {
		tempNode = tempNode->next;
	}
	tempNode->prev->next = NULL;
	delete(tempNode);
	std::cout << "Deleted the last node." << std::endl;
}

// Deletes a node in the list by finding a key
nodeDouble* deleteNodeByKeyDouble(nodeDouble** head, int key) {
	nodeDouble* tempNode = *head;
	nodeDouble* prevNode = NULL;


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


// inserts a node into the head of the list using the last element
void pushCircle(nodeCircle** last, int data) {
	nodeCircle* newNode = new nodeCircle;
	newNode->data = data;

	if (!(*last)) {
		std::cout << "Inserted " << data << " as the only node" << std::endl;
		newNode->next = newNode;
		(*last) = newNode;
		return;
	}

	newNode->next = (*last)->next;  // New node points to the old first node (last->next)
	(*last)->next = newNode;
	cout << "Pushed " << data << " to the front" << endl;
	return;
}

// inserts a node into the end of a list using the last element.
void attachCircle(nodeCircle** last, int data) {
	nodeCircle* newNode = new nodeCircle;
	newNode->data = data;

	if (!(*last)) {
		newNode->next = newNode;
		(*last) = newNode;
		std::cout << "Inserted " << data << " as the only node" << std::endl;
		return;
	}
	newNode->next = (*last)->next;
	(*last)->next = newNode;
	*last = newNode;
	std::cout << "Attached " << data << " to the end" << std::endl;
	return;
}

nodeCircle* insertCircle(nodeCircle** last, int data, int key) {

	if (!(*last)) {
		std::cout << "Error: list is empty" << std::endl;
		return NULL;
	}
	nodeCircle* tempNode = (*last)->next;

	do {
		if (tempNode->data == key) {
			nodeCircle* newNode = new nodeCircle;
			newNode->data = data;
			newNode->next = tempNode->next;
			tempNode->next = newNode;

			if (tempNode == *last) (*last) = newNode;

			cout << "Inserted new Node " << data << " into list" << std::endl;
			return (*last);
		}
		tempNode = tempNode->next;
	} while (tempNode != (*last)->next);

	cout << "Error: key not present in list" << std::endl;
	return (*last);
}

void deleteFirstNodeCircle(nodeCircle** last) {
	if (!(*last)) {
		std::cout << "Error: list is empty" << std::endl;
		return;
	}
	else if ((*last )== (*last)->next) {
		std::cout << "Deleted " << (*last)->data << ", the only node" << std::endl;
		delete((*last));
		(*last) = NULL;
		return;
	}
	nodeCircle* tempNode = (*last)->next;
	(*last)->next = (*last)->next->next;
	std::cout << "Deleted " << tempNode->data << ", the first node" << std::endl;
	delete(tempNode);
	return;
}

void deleteEndNodeCircle(nodeCircle** last) {
	if (!(*last)) {
		std::cout << "Error: list is empty" << std::endl;
		return;
	}

	if ((*last)->next == *last) {
		std::cout << "Deleted " << (*last)->data << std::endl;
		delete* last;  
		*last = NULL;
		return;
	}

	nodeCircle* tempNode = (*last);
	while (tempNode->next != (*last)) {
		tempNode = tempNode->next;
	}

	tempNode->next = (*last)->next;
	std::cout << "Deleted " << tempNode->data << std::endl;
	delete((*last));
	(*last) = tempNode;
	return;
}

void deleteNodeByKeyCircle(nodeCircle** last, int key) {
	if (!(*last)) {
		std::cout << "Error: list is empty" << std::endl;
		return;
	}
	if ((*last) == (*last)->next && (*last)->data == key) {
		delete (*last);
		(*last) = NULL;
		return;
	}
	nodeCircle* tempNode = (*last);
	while (tempNode->next != (*last) && tempNode->next->data != key) {
		tempNode = tempNode->next;
	}

	if (tempNode->next->data == key) {
		if (tempNode->next == (*last)) {
			std::cout << "Deleted " << (*last)->data << std::endl;
			tempNode->next = (*last)->next;
			nodeCircle* nodeToDelete = (*last);
			(*last) = tempNode;
			delete(nodeToDelete);
			return;
		}

		nodeCircle* nodeToDelete = tempNode->next;
		tempNode->next = tempNode->next->next;
		std::cout << "Deleted " << nodeToDelete->data << std::endl;
		delete(nodeToDelete);

		return;
	}

	cout << "Could not find key in linked list" << endl;
	return;
}

void displayListCircle(nodeCircle* last) {
	if (!last) {
		cout << "Error: Cannot display list, list is empty" << endl;
		return;
	}
	
	nodeCircle* tempNode = last->next;

	do {
		cout << tempNode->data << "->";
		tempNode = tempNode->next;
	} while (tempNode != last->next);

	cout << "End of list" << endl;
	return;
}

bool searchListCircle(nodeCircle* last, int key) {
	if (!last) {
		cout << "Error: List is empty so doesn't contain element" << endl;
		return false;
	}

	nodeCircle* tempNode = last->next;
	if (tempNode->data == key) {
		return true;
	}


	do {
		tempNode = tempNode->next;
	} while (tempNode != last->next && tempNode->data != key);

	if (tempNode->data == key) {
		return true;
	}
	else {
		return false;
	}
}



int main()
{
	int input;
	do {
		std::cout << "Press 1 to: Select doubly linked list" << std::endl;
		std::cout << "Press 2 to: Select circularlly linked list" << std::endl;
		std::cout << "Press ESC to exit the program" << std::endl;
		input = _getch();
		nodeDouble* head = nullptr;
		nodeCircle* headCircle = nullptr;
		if (input == 49) {
			std::cout << "Press 1 to: Insert a node" << std::endl;
			std::cout << "Press 2 to: Delete a node" << std::endl;
			std::cout << "Press 3 to: Search for a node according to its key" << std::endl;
			std::cout << "Press 4 to: Display the doubly linked list" << std::endl;
			std::cout << "Press E to exit the doubly linked list" << std::endl;

			while (input != 69 && input != 101 && input != 27)
			{
				input = _getch();

				if (input == 49) {
					std::cout << "Press 1 to: Insert a node at the front of a doubly linked list" << std::endl;
					std::cout << "Press 2 to: Insert a node at the end of a doubly linked list" << std::endl;
					std::cout << "Press 3 to: Insert a node after another node" << std::endl;
					input = _getch();
					if (input == 49) {
						std::cout << std::endl << "Enter the value to insert into the linked list: ";
						std::cin >> input;
						pushDouble(&head, input);
					}
					else if (input == 50) {
						std::cout << std::endl << "Enter the value to insert into the linked list: ";
						std::cin >> input;
						attachDouble(&head, input);
					}
					else if (input == 51) {
						std::cout << "Enter the value for the node you want to insert after" << std::endl;
						std::cin >> input;
						nodeDouble* tempNode = head;
						while (tempNode && tempNode->data != input) {
							tempNode = tempNode->next;
						}
						if (tempNode) {
							std::cout << std::endl << "Enter the value to insert into the linked list: ";
							std::cin >> input;
							insertDouble(&tempNode, input);
						}
						else {
							std::cout << "Error: Node value is not present in the list" << std::endl;
						}
					}
				}
				else if (input == 50) {
					std::cout << "Press 1 to: Delete the first node in a doubly linked list" << std::endl;
					std::cout << "Press 2 to: Delete a node at the end of a doubly linked list" << std::endl;
					std::cout << "Press 3 to: Delete a node by key" << std::endl;
					input = _getch();
					if (input == 49) {
						deleteFirstNodeDouble(&head);
					}
					else if (input == 50) {
						deleteEndNodeDouble(&head);
					}
					else if (input == 51) {
						std::cout << "Enter the value to be deleted. Once done click enter: ";
						std::cin >> input;

						deleteNodeByKeyDouble(&head, input);
					}
				}
				else if (input == 51) { // Finds if the key is in the list
					std::cout << "Enter the key you wish to search for: ";
					std::cin >> input;
					if (searchListDouble(head, input)) std::cout << input << " is present in the list." << std::endl;
					else std::cout << input << " is not present in the list." << std::endl;
				}
				else if (input == 52) {
					displayListDouble(head);
				}
			}
		}
		else if (input == 50) {
			//todo, circular linked list
			std::cout << "Press 1 to: Insert a node" << std::endl;
			std::cout << "Press 2 to: Delete a node" << std::endl;
			std::cout << "Press 3 to: Search for a node according to its key" << std::endl;
			std::cout << "Press 4 to: Display the circularly linked list" << std::endl;
			std::cout << "Press E to exit the circularlly linked list" << std::endl;

			while (input != 69 && input != 101 && input != 27)
			{
				input = _getch();

				if (input == 49) {
					cout << "Press 1 to: Insert a node at the front of a circularly linked list" << std::endl;
					cout << "Press 2 to: Insert a node at the end of a circularly linked list" << std::endl;
					cout << "Press 3 to: Insert a node after another node" << std::endl;

					input = _getch();

					if (input == 49) {
						std::cout << std::endl << "Enter the value to insert into the linked list: ";
						std::cin >> input;
						pushCircle(&headCircle, input);
					}
					else if (input == 50) {
						cout << std::endl << "Enter the value to insert into the linked list: ";
						cin >> input;
						attachCircle(&headCircle, input);
					}
					else if (input == 51) {
						cout << "Enter the value for the node you want to insert after" << std::endl;
						cin >> input;
						int key = input;
						cout << std::endl << "Enter the value to insert into the linked list: ";
						cin >> input;
						insertCircle(&headCircle, input, key);
					}
					else {
						cout << "Error: Node value is not present in the list" << std::endl;
					}
				}
				if (input == 50) {
					cout << "Press 1 to: Delete a node at the front of a circularly linked list" << std::endl;
					cout << "Press 2 to: Delete a node at the end of a circularly linked list" << std::endl;
					cout << "Press 3 to: Delete a node by key" << std::endl;

					input = _getch();
					
					if (input == 49) {
						deleteFirstNodeCircle(&headCircle);
					}
					else if (input == 50) {
						deleteEndNodeCircle(&headCircle);
					}
					else if (input == 51) {
						cout << "Enter the value to be deleted. Once done click enter: ";
						cin >> input;

						deleteNodeByKeyCircle(&headCircle, input);
					}
				}
				else if (input == 51) { // Finds if the key is in the list
					std::cout << "Enter the key you wish to search for: ";
					std::cin >> input;
					if (searchListCircle(headCircle, input)) std::cout << input << " is present in the list." << std::endl;
					else std::cout << input << " is not present in the list." << std::endl;
				}
				else if (input == 52) {
					displayListCircle(headCircle);
				}
			}
		}
	} while (input != 27);
}