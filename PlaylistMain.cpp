#include <iostream>
#include <string>

using namespace std;

class Node {
public:
	string title;
	string artist;
	int duration;

	Node* prev;
	Node* next;
	Node(string t, string a, int d);
};

Node::Node(string t, string a, int d) {
	title = t;
	artist = a;
	duration = d;

	prev = NULL;
	next = NULL;
}

class Playlist {
public:
	Node* head;
	Node* tail;
	int nodecount;
	Playlist();

	// Operations
	void add2end(string, string, int);
	void add2beginning(string, string, int);
	void remove(string);
	void displayffirst();
	void displayfend();
	void search(string);
	int totalnum();
	void swap();
	void sortascending();
};
Playlist::Playlist() {
	head = tail = NULL;
	nodecount = 0;
}

void Playlist::add2end(string title, string artist, int duration) {
	Node* nptr = new Node(title, artist, duration);

	if (head == NULL) {
		head = tail = nptr;
		nodecount++;
		cout << "The song " << nptr->title << " by " << nptr->artist << " (" << nptr->duration << ") is added to the end of the playlist." << endl;
	}
	else {
		tail->next = nptr;
		nptr->prev = tail;
		tail = nptr;
		nodecount++;
		cout << "The song " << nptr->title << " by " << nptr->artist << " (" << nptr->duration << ") is added to the end of the playlist." << endl;
	}

}
void Playlist::add2beginning(string title, string artist, int duration) {
	Node* nptr = new Node(title, artist, duration);

	if (head == NULL) {
		head = tail = nptr;
		nodecount++;
		cout << "The song " << nptr->title << " by " << nptr->artist << " (" << nptr->duration << ") is added to the beginning of the playlist." << endl;
	}
	else {
		nptr->next = head;
		head->prev = nptr;
		head = nptr;
		nodecount++;
		cout << "The song " << nptr->title << " by " << nptr->artist << " (" << nptr->duration << ") is added to the beginning of the playlist." << endl;
	}
}

void Playlist::remove(string title) {
	Node* t = head;

	if (head == NULL) {
		return;
	}

	// Remove from the 1 node list
	if (t == head && t->title == title && head->next == NULL) {
		head = tail = NULL;
		delete t;
		nodecount--;
		return;
	}


	// Remove from beginning of the list
	if (t == head && t->title == title) {
		head = head->next;
		head->prev = NULL;
		delete t;
		nodecount--;
		return;
	}
	// Remove from either middle or end
	Node* prevNode = t->prev;

	while (t) {
		if (t->title == title) {
			break;
		}
		else {
			prevNode = t;
			t = t->next;
		}
	}
	if (t == NULL) { // The value isn't in the list
		cout << "The value you are searching for is not in the list!" << endl;
		return;
	}
	else if (t == tail) {
		tail = prevNode;
		tail->next = NULL;
		delete t;
		nodecount--;
	}
	// remove from middle
	else {
		prevNode->next = t->next;
		t->next->prev = prevNode;
		delete t;
		nodecount--;
	}
}

void Playlist::search(string title) {
	if (head == NULL) {
		cout << "The list is empty!" << endl;
		return;
	}
	// Traversing the doubly linked list
	Node* t = head;
	while (t) {
		if (t->title == title) {
			break;
		}
		else {
			t = t->next;
		}
	}
	// Value not in the list
	if (t == NULL) {
		cout << "The song you are searching for is not in the list!" << endl;
	}
	// Value in the list
	else {
		cout << "The name of the song: " << t->title << ", The group name: "
			<< t->artist << ", The duration of the song: " << t->duration << endl;
	}
}

int Playlist::totalnum() {
	return nodecount;
}

void Playlist::swap() {
	int randnum1;
	int randnum2;

	srand(time(0));
	// Generate random number from 1 to node number in the list [0,nodecount-1]
	randnum1 = rand() % nodecount;
	randnum2 = rand() % nodecount;

	if ((head == NULL) || (randnum1 == randnum2))
		return;

	Node* dummy = new Node("", "", 0);
	Node* first = head;
	Node* second = head;

	while (randnum1 > 0 || randnum2 > 0) {
		if (randnum1 > 0) {
			first = first->next;
		}
		if (randnum2 >= 0) {
			second = second->next;
		}
		randnum1--;
		randnum2--;
	}
	// Assigning the values
	dummy->title = first->title; dummy->artist = first->artist; dummy->duration = first->duration;
	first->title = second->title; first->artist = second->artist; first->duration = second->duration;
	second->title = dummy->title; second->artist = dummy->artist; second->duration = dummy->duration;
	delete dummy;
}

void Playlist::sortascending() {
	bool swapped;
	Node* dummy = new Node("", "", 0);
	Node* temp = head;

	for (int i = 0; i < nodecount - 1; i++) {
		swapped = false;
		for (int j = 0; j < (nodecount - i - 1); j++) {
			if (temp->duration >= temp->next->duration) {
				dummy->title = temp->title; dummy->artist = temp->artist; dummy->duration = temp->duration;
				temp->title = temp->next->title; temp->artist = temp->next->artist; temp->duration = temp->next->duration;
				temp->next->title = dummy->title; temp->next->artist = dummy->artist; temp->next->duration = dummy->duration;
				swapped = true;
			}
			temp = temp->next;
		}
		temp = head;
		if (swapped == false) {
			break;
		}
	}
}

void Playlist::displayffirst() {
	Node* t = head;
	if (t == NULL) {
		cout << "Playlist is empty!" << endl;
		return;
	}
	while (t) {
		cout << "The name of the song: " << t->title << ", The group name: "
			<< t->artist << ", The duration of the song: " << t->duration << endl;

		t = t->next;
	}

}
void Playlist::displayfend() {
	Node* t = tail;
	if (t == NULL) {
		cout << "Playlist is empty!" << endl;
		return;
	}
	while (t) {
		cout << "The name of the song: " << t->title << ", The group name: "
			<< t->artist << ", The duration of the song: " << t->duration << endl;
		t = t->prev;
	}
}

int main() {
	int choice;
	string name;
	string artist;
	int duration;

	Playlist songList;

	while (true) {
		cout << "========== Melody Manager ==========" << endl;
		cout << "1. Add Song to Front" << endl;
		cout << "2. Add Song to End" << endl;
		cout << "3. Remove Song" << endl;
		cout << "4. Display Playlist (Forward)" << endl;
		cout << "5. Display Playlist (Backward)" << endl;
		cout << "6. Search Song" << endl;
		cout << "7. Show Total Songs" << endl;
		cout << "8. Shuffle Playlist" << endl;
		cout << "9. Sort by Duration" << endl;
		cout << "0. Exit" << endl;
		cout << "====================================" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		switch (choice) {
		case 1:
			cout << "Enter the name of the song: ";
			getline(cin, name);
			cout << "Enter the artist of the song: ";
			getline(cin, artist);
			cout << "Enter the song duration in (s): ";
			cin >> duration;
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			songList.add2beginning(name, artist, duration);
			break;
		case 2:
			cout << "Enter the name of the song: ";
			getline(cin, name);
			cout << "Enter the artist of the song: ";
			getline(cin, artist);
			cout << "Enter the song duration in (s): ";
			cin >> duration;
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			songList.add2end(name, artist, duration);
			break;
		case 3:
			cout << "Enter the name of the song: ";
			getline(cin, name);
			songList.remove(name);
			break;
		case 4:
			songList.displayffirst();
			break;
		case 5:
			songList.displayfend();
			break;
		case 6:
			cout << "Enter the name of the song: ";
			getline(cin, name);
			songList.search(name);
			break;
		case 7:
			cout << songList.totalnum() << endl;
			break;
		case 8:
			songList.swap();
			break;
		case 9:
			songList.sortascending();
			break;
		case 0:
			exit(0);
		default:
			break;
		}
	}
	return 0;
}