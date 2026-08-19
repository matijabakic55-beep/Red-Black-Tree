#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <fstream>
#include <iomanip>
#include <windows.h>
using namespace std;

class Process {
public:
    string name;
    int timeToComplete = 0;
    int maximumWaitingTime = 0;
    int waitingTime = 0;
    int executionTime = 0;
};

class Node {
public:
    Process* processes[3] = {nullptr};
    Node *farLeft = nullptr;
    Node *left = nullptr;
    Node *right = nullptr;
    Node *farRight = nullptr;
    Node *parent = nullptr;
};

class Tree {
public:
    Node *root = nullptr;
};

Tree* createTree() {
    Tree *tree = new Tree;
    tree -> root = nullptr;
    return tree;
}

void deleteNode(Node *node) {
    for (int i = 0; i < 3; i++) {
        delete node -> processes[i];
    }
    delete node;
}

//level-order algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 135. strana
void deleteTree(Tree *tree) {
    queue <Node*> levelQueue;
    Node *root = tree -> root;
    Node *next = root;
    if (next == nullptr) return;
    levelQueue.push(next);
    while (!levelQueue.empty()) {
        next = levelQueue.front();
        levelQueue.pop();
        if (next -> farLeft != nullptr) levelQueue.push(next -> farLeft);
        if (next -> left != nullptr) levelQueue.push(next -> left);
        if (next -> right != nullptr)  levelQueue.push(next -> right);
        if (next -> farRight != nullptr) levelQueue.push(next -> farRight);
        deleteNode(next);
    }
    delete tree;
}

vector <string*> loadListFile(string &filename) {
    vector <string*> wholeFile;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File named " + filename + " doesn't exsist." << endl;
        return wholeFile;
    }
    string line;
    int i;
    string name, firstTime, secondTime;
    while (getline(file, line)) {
        if (line == "") break;
        i = 0;
        name = "";
        firstTime = "";
        secondTime = "";
        while (line[i] != ' ') name += line[i++];
        i++;
        while (line[i] != ' ') firstTime += line[i++];
        i++;
        while (i < line.length()) secondTime += line[i++];
        string* list = new string[3];
        list[0] = name;
        list[1] = firstTime;
        list[2] = secondTime;
        wholeFile.push_back(list);
    }
    file.close();
    return wholeFile;
}

void becomeKey (Process *first, Process *second) {
    first -> name = second -> name;
    first ->  timeToComplete = second -> timeToComplete;
    first -> maximumWaitingTime = second -> maximumWaitingTime;
    first -> waitingTime = second -> waitingTime;
    first -> executionTime = second -> executionTime;
}

void connectNodesLeft (Node *first, Node *second) {
    delete first -> processes[0];
    delete first -> processes[2];
    first -> processes[0] = nullptr;
    first -> processes[2] = nullptr;
    second -> left = first -> farLeft;
    second -> right = first -> left;
    first -> left = first -> right;
    first -> right = first -> farRight;
    first -> farLeft = nullptr;
    first -> farRight = nullptr;
    if (first -> left) first -> left -> parent = first;
    if (first -> right) first -> right -> parent = first;
    if (second -> left) second -> left -> parent = second;
    if (second -> right) second -> right -> parent = second;
}

void connectNodesRight (Node *first, Node *second) {
    delete first -> processes[0];
    delete first -> processes[2];
    first -> processes[0] = nullptr;
    first -> processes[2] = nullptr;
    second -> left = first -> right;
    second -> right = first -> farRight;
    first -> right = first -> left;
    first -> left = first -> farLeft;
    first -> farLeft = nullptr;
    first -> farRight = nullptr;
    if (first -> left) first -> left -> parent = first;
    if (first -> right) first -> right -> parent = first;
    if (second -> left) second -> left -> parent = second;
    if (second -> right) second -> right -> parent = second;
}

void split (Node *node) {
    Node *p = node;
    while (true) {
        if (p -> parent == nullptr) {
            Node *firstSon = new Node;
            Node *secondSon = new Node;
            firstSon -> processes[1] = new Process;
            secondSon -> processes[1] = new Process;
            becomeKey(firstSon -> processes[1], p -> processes[0]);
            becomeKey(secondSon -> processes[1], p -> processes[2]);
            delete p -> processes[0];
            delete p -> processes[2];
            p -> processes[0] = nullptr;
            p -> processes[2] = nullptr;
            firstSon -> left = p -> farLeft;
            firstSon -> right = p -> left;
            secondSon -> left = p -> right;
            secondSon -> right = p -> farRight;
            firstSon -> parent = p;
            secondSon -> parent = p;
            if (p -> farLeft) p -> farLeft -> parent = firstSon;
            if (p -> left) p -> left -> parent = firstSon;
            if (p -> right)p -> right -> parent = secondSon;
            if (p -> farRight) p -> farRight -> parent = secondSon;
            p -> farLeft = nullptr;
            p -> farRight = nullptr;
            p -> left = firstSon;
            p -> right = secondSon;
            break;
        }
        if (p -> parent -> processes[0] == nullptr && p -> parent -> processes[2] == nullptr) {
            Node *firstSon = new Node;
            firstSon -> processes[1] = new Process;
            firstSon -> parent = p -> parent;
            if (p -> parent -> left == p) {
                p -> parent -> processes[0] = new Process;
                becomeKey(p -> parent -> processes[0], p -> processes[1]);
                p -> parent -> farLeft = firstSon;
                becomeKey(firstSon -> processes[1], p -> processes[0]);
                becomeKey(p -> processes[1], p -> processes[2]);
                connectNodesLeft(p, firstSon);
                break;
            }
            if (p -> parent -> right == p) {
                p -> parent -> processes[2] = new Process;
                becomeKey(p -> parent -> processes[2], p -> processes[1]);
                p -> parent -> farRight = firstSon;
                becomeKey(firstSon -> processes[1], p -> processes[2]);
                becomeKey(p -> processes[1], p -> processes[0]);
                connectNodesRight (p, firstSon);
                break;
            }
        }
        else {
            if (p -> parent -> processes[0] == nullptr) {
                Node *firstSon = new Node;
                p -> parent -> processes[0] = new Process;
                firstSon -> processes[1] = new Process;
                firstSon -> parent = p -> parent;
                if (p -> parent -> left == p) {
                    becomeKey(p -> parent -> processes[0], p -> processes[1]);
                    p -> parent -> farLeft = firstSon;
                    becomeKey(firstSon -> processes[1], p -> processes[0]);
                    becomeKey(p -> processes[1], p -> processes[2]);
                    connectNodesLeft(p, firstSon);
                    break;
                }
                if (p -> parent -> right == p) {
                    becomeKey(p -> parent -> processes[0], p -> parent -> processes[1]);
                    becomeKey(p -> parent -> processes[1], p -> processes[1]);
                    p -> parent -> farLeft = p -> parent -> left;
                    p -> parent -> left = p -> parent -> right;
                    p -> parent -> right = firstSon;
                    becomeKey(firstSon -> processes[1], p -> processes[2]);
                    becomeKey(p -> processes[1], p -> processes[0]);
                    connectNodesRight (p, firstSon);
                    break;
                }
                if (p -> parent -> farRight == p) {
                    becomeKey(p -> parent -> processes[0], p -> parent -> processes[1]);
                    becomeKey(p -> parent -> processes[1], p -> parent -> processes[2]);
                    becomeKey(p -> parent -> processes[2], p -> processes[1]);
                    p -> parent -> farLeft = p -> parent -> left;
                    p -> parent -> left = p -> parent -> right;
                    p -> parent -> right = p -> parent -> farRight;
                    p -> parent -> farRight = firstSon;
                    becomeKey(firstSon -> processes[1], p -> processes[2]);
                    becomeKey(p -> processes[1], p -> processes[0]);
                    connectNodesRight (p, firstSon);
                    break;
                }
            }
            else {
                if (p -> parent -> processes[2] == nullptr) {
                    Node *firstSon = new Node;
                    p -> parent -> processes[2] = new Process;
                    firstSon -> processes[1] = new Process;
                    firstSon -> parent = p -> parent;
                    if (p -> parent -> farLeft == p) {
                        becomeKey(p -> parent -> processes[2], p -> parent -> processes[1]);
                        becomeKey(p -> parent -> processes[1], p -> parent -> processes[0]);
                        becomeKey(p -> parent -> processes[0], p -> processes[1]);
                        p -> parent -> farRight = p -> parent -> right;
                        p -> parent -> right = p -> parent -> left;
                        p -> parent -> left = firstSon;
                        becomeKey(firstSon -> processes[1], p -> processes[2]);
                        becomeKey(p -> processes[1], p -> processes[0]);
                        connectNodesRight(p, firstSon);
                        break;
                    }
                    if (p -> parent -> left == p) {
                        becomeKey(p -> parent -> processes[2], p -> parent -> processes[1]);
                        becomeKey(p -> parent -> processes[1], p -> processes[1]);
                        p -> parent -> farRight = p -> parent -> right;
                        p -> parent -> right = p -> parent -> left;
                        p -> parent -> left = firstSon;
                        becomeKey(firstSon -> processes[1], p -> processes[0]);
                        becomeKey(p -> processes[1], p -> processes[2]);
                        connectNodesLeft(p, firstSon);
                        break;
                    }
                    if (p -> parent -> right == p) {
                        becomeKey(p -> parent -> processes[2], p -> processes[1]);
                        p -> parent -> farRight = firstSon;
                        becomeKey(firstSon -> processes[1], p -> processes[2]);
                        becomeKey(p -> processes[1], p -> processes[0]);
                        connectNodesLeft(p, firstSon);
                        break;
                    }
                }
            }
        }
        p = p -> parent;
    }
}

void insertKey(Tree *tree, Process *newProcess) {
    if (!tree) return;
    if (tree->root == nullptr) {
        tree->root = new Node;
        tree->root->processes[1] = new Process;
        becomeKey(tree->root->processes[1], newProcess);
        return;
    }
    Node *root = tree -> root;
    Node *p = root;
    while (true) {
        if (p -> processes[1] -> waitingTime <= newProcess -> waitingTime) {
            if (p -> processes[2] != nullptr) {
                if (p -> processes[2] -> waitingTime > newProcess -> waitingTime) {
                    if (p -> right == nullptr) {
                        if (p -> processes[0] == nullptr) {
                            p -> processes[0] = new Process;
                            becomeKey(p -> processes[0], p -> processes[1]);
                            becomeKey(p -> processes[1], newProcess);
                            break;
                        }
                        else {
                            split(p);
                            p = tree -> root;
                        }
                    }
                    else {
                        p = p -> right;
                    }
                }
                else {
                    if (p -> farRight == nullptr) {
                        if (p -> processes[0] == nullptr) {
                            p -> processes[0] = new Process;
                            becomeKey(p -> processes[0], p -> processes[1]);
                            becomeKey(p -> processes[1], p -> processes[2]);
                            becomeKey(p -> processes[2], newProcess);
                            break;
                        }
                        else {
                            split(p);
                            p = tree -> root;
                        }
                    }
                    else {
                        p = p -> farRight;
                    }
                }
            }
            else {
                if (p -> right == nullptr) {
                    p -> processes[2] = new Process;
                    becomeKey(p -> processes[2], newProcess);
                    break;
                }
                else {
                    p = p -> right;
                }
            }
        }
        else {
            if (p -> processes[0] != nullptr) {
                if (p -> processes[0] -> waitingTime < newProcess -> waitingTime) {
                    if (p -> left == nullptr) {
                        if (p -> processes[2] == nullptr) {
                            p -> processes[2] = new Process;
                            becomeKey(p -> processes[2], p -> processes[1]);
                            becomeKey(p -> processes[1], newProcess);
                            break;
                        }
                        else {
                            split(p);
                            p = tree -> root;
                        }
                    }
                    else {
                        p = p -> left;
                    }
                }
                else {
                    if (p -> farLeft == nullptr) {
                        if (p -> processes[2] == nullptr) {
                            p -> processes[2] = new Process;
                            becomeKey(p -> processes[2], p -> processes[1]);
                            becomeKey(p -> processes[1], p -> processes[0]);
                            becomeKey(p -> processes[0], newProcess);
                            break;
                        }
                        else {
                            split(p);
                            p = tree -> root;
                        }
                    }
                    else {
                        p = p -> farLeft;
                    }
                }
            }
            else {
                if (p -> left == nullptr) {
                    p -> processes[0] = new Process;
                    becomeKey(p -> processes[0], newProcess);
                    break;
                }
                else {
                    p = p -> left;
                }
            }
        }
    }
}

//bst search-i algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 226. strana
Node* searchNodeWaitingTime(Tree *tree, int time) {
    Node *p = tree -> root;
    while (p != nullptr) {
        if (p -> processes[1] -> waitingTime == time) break;
        if (p -> processes[1] -> waitingTime > time) {
            if (p -> processes[0]) {
                if (p -> processes[0] -> waitingTime == time) break;
                if (p -> processes[0] -> waitingTime < time) p = p -> left;
                else p = p -> farLeft;
            }
            else p = p -> left;
        }
        else {
            if (p -> processes[2]) {
                if (p -> processes[2] -> waitingTime == time) break;
                if (p -> processes[2] -> waitingTime < time) p = p -> farRight;
                else p = p -> right;
            }
            else p = p -> right;
        }
    }
    return p;
}

//bst search-i algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 226. strana
Node* searchNodeWaitingTimeName(Tree *tree, int time, string label) {
    Node *p = tree -> root;
    while (p != nullptr) {
        if (p -> processes[1] -> waitingTime == time && p -> processes[1] -> name == label) break;
        if (p -> processes[1] -> waitingTime > time) {
            if (p -> processes[0]) {
                if (p -> processes[0] -> waitingTime == time && p -> processes[0] -> name == label) break;
                if (p -> processes[0] -> waitingTime < time) p = p -> left;
                else p = p -> farLeft;
            }
            else p = p -> left;
        }
        else {
            if (p -> processes[2]) {
                if (p -> processes[2] -> waitingTime == time && p -> processes[2] -> name == label) break;
                if (p -> processes[2] -> waitingTime < time) p = p -> farRight;
                else p = p -> right;
            }
            else p = p -> right;
        }
    }
    return p;
}

Node *searchNodeMaximumWaitingTime(Tree *tree, int time) {
    queue <Node*> levelQueue;
    Node *root = tree -> root;
    Node *p = root;
    levelQueue.push(p);
    while (!levelQueue.empty()) {
        p = levelQueue.front();
        levelQueue.pop();
        if (p -> processes[1] -> maximumWaitingTime == time) return p;
        if (p -> processes[0]) {
            if (p -> processes[0] -> maximumWaitingTime == time) return p;
        }
        if (p -> processes[2]) {
            if (p -> processes[2] -> maximumWaitingTime == time) return p;
        }
        if (p -> farLeft != nullptr) levelQueue.push(p -> farLeft);
        if (p -> left != nullptr) levelQueue.push(p -> left);
        if (p -> right != nullptr)  levelQueue.push(p -> right);
        if (p -> farRight != nullptr) levelQueue.push(p -> farRight);
    }
    return nullptr;
}

void clear(Node* p, int i) {
    delete p -> processes[i];
    p -> processes[i] = nullptr;
}

//bst min algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 227. strana
Node *min(Node *root) {
    Node *p = root;
    while (p -> farLeft != nullptr) {
        p = p -> farLeft;
    }
    return p;
}

//bst succ algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 228. strana
Node *findSucc(Node *r, int time) {
    int k = 0;
    if (r -> processes[0]) {
        if (r -> processes[0] -> waitingTime == time) {
            k = 0;
        }
    }
    if (r -> processes[1] -> waitingTime == time) k = 1;
    if (r -> processes[2]) {
        if (r -> processes[2] -> waitingTime == time) {
            k = 2;
        }
    }
    Node *p = r;
    if (k == 0) {
        if (p -> left != nullptr) {
            return min(p -> left);
        }
    }
    if (k == 1) {
        if (p -> right != nullptr) {
            return min(p -> right);
        }
    }
    if (k == 2) {
        if (p -> farRight != nullptr) {
            return min(p -> farRight);
        }
    }
}

void merge(Tree *tree, Node *p) {
    while (true) {
        if (p -> parent == nullptr) {
            if (p -> processes[0] != nullptr || p -> processes[1] != nullptr || p -> processes[2] != nullptr) return;
            Node* son = nullptr;
            if (p -> farLeft)  son = p->farLeft;
            if (p -> left) {
                if (son) return;
                son = p -> left;
            }
            if (p->right) {
                if (son) return;
                son = p -> right;
            }
            if (p -> farRight) {
                if (son) return;
                son = p -> farRight;
            }
            if (!son) {
                tree -> root = nullptr;
                deleteNode(p);
                return;
            }
        }
        p -> processes[1] = new Process;
        if (p -> parent -> farLeft == p) {
            Node *parent = p -> parent;
            Node *left = parent -> left;
            if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                becomeKey(p -> processes[1], p -> parent -> processes[0]);
                becomeKey(parent -> processes[0], left -> processes[1]);
                becomeKey(left -> processes[1], left -> processes[2]);
                clear(left, 2);
                break;
            }
            if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                becomeKey(p -> processes[1], parent ->  processes[0]);
                becomeKey(parent -> processes[0], left -> processes[0]);
                clear(left, 0);
                break;
            }
            if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                becomeKey(p -> processes[1], parent -> processes[0]);
                p -> processes[2] = new Process;
                becomeKey(p -> processes[2], left -> processes[0]);
                becomeKey(parent -> processes[0], left -> processes[1]);
                becomeKey(left -> processes[1], left -> processes[2]);
                clear(left, 0);
                clear(left, 2);
                break;
            }
            if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                p -> processes[2] = new Process;
                becomeKey(p -> processes[2], left -> processes[1]);
                becomeKey(p -> processes[1], parent -> processes[0]);
                clear(parent, 0);
                clear(left, 1);
                Node *a = left -> left;
                Node *b = left -> right;
                p -> farLeft = p -> left;
                p -> left = p -> right;
                p -> right = a;
                p -> farRight = b;
                if (a) a -> parent = p;
                if (b) b -> parent = p;
                left -> parent = nullptr;
                parent -> left = nullptr;
                break;
            }
        }
        if (p -> parent -> farRight == p) {
            Node *parent = p -> parent;
            Node *right = parent -> right;
            if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                becomeKey(p -> processes[1], parent -> processes[2]);
                becomeKey(parent -> processes[2], right -> processes[2]);
                clear(right, 2);
                break;
            }
            if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                becomeKey(p -> processes[1], parent -> processes[2]);
                becomeKey(parent -> processes[2], right -> processes[1]);
                becomeKey(right -> processes[1], right -> processes[0]);
                clear(right, 0);
                break;
            }
            if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                becomeKey(p -> processes[1], parent -> processes[2]);
                p -> processes[0] = new Process;
                becomeKey(p -> processes[0], right -> processes[2]);
                becomeKey(parent -> processes[2], right -> processes[1]);
                becomeKey(right -> processes[1], right -> processes[0]);
                clear(right, 0);
                clear(right, 2);
                break;
            }
            if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                p -> processes[0] = new Process;
                becomeKey(p -> processes[0], right -> processes[1]);
                becomeKey(p -> processes[1], parent -> processes[2]);
                clear(parent, 2);
                clear(p, 1);
                Node *a = right -> left;
                Node *b = right -> right;
                p -> farRight = p -> right;
                p -> right = p -> left;
                p -> left = b;
                p -> farLeft = a;
                if (a) a -> parent = p;
                if (b) b -> parent = p;
                right -> parent = nullptr;
                parent -> right = nullptr;
                break;
            }
        }
        if (p -> parent -> left == p) {
            if (p -> parent -> farLeft != nullptr) {
                Node *parent = p -> parent;
                Node *farLeft = parent -> farLeft;
                if (farLeft -> processes[0] == nullptr && farLeft -> processes[2] != nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[0]);
                    becomeKey(parent -> processes[0], farLeft -> processes[2]);
                    clear(farLeft, 2);
                    break;
                }
                if (farLeft -> processes[0] != nullptr && farLeft -> processes[2] == nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[0]);
                    becomeKey(parent -> processes[0], farLeft -> processes[1]);
                    becomeKey(farLeft -> processes[1], farLeft -> processes[0]);
                    clear(farLeft, 0);
                    break;
                }
                if (farLeft -> processes[0] != nullptr && farLeft -> processes[2] != nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[0]);
                    p -> processes[0] = new Process;
                    becomeKey(p -> processes[0], farLeft -> processes[2]);
                    becomeKey(parent -> processes[0], farLeft -> processes[1]);
                    becomeKey(farLeft -> processes[1], farLeft -> processes[0]);
                    clear(farLeft, 0);
                    clear(farLeft, 2);
                    break;
                }
                if (farLeft -> processes[0] == nullptr && farLeft -> processes[2] == nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[0]);
                    p -> processes[0] = new Process;
                    becomeKey(p -> processes[0], farLeft -> processes[1]);
                    clear(farLeft, 1);
                    clear(parent, 0);
                    parent -> farLeft = nullptr;
                    deleteNode(farLeft);
                    break;
                }
            }
            else {
                Node *parent = p -> parent;
                Node *right = parent -> right;
                if (parent -> farRight != nullptr){
                    if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[2]);
                        parent -> processes[0] = new Process;
                        becomeKey(parent -> processes[0], right -> processes[1]);
                        becomeKey(right -> processes[1], right -> processes[2]);
                        clear(parent, 2);
                        clear(right, 2);
                        parent -> farLeft = parent -> left;
                        parent -> farLeft -> parent = parent;
                        parent -> left = parent -> right;
                        parent -> right = parent -> farRight;
                        parent -> farRight = nullptr;
                        break;
                    }
                    if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[2]);
                        parent -> processes[0] = new Process;
                        becomeKey(parent -> processes[0], right -> processes[0]);
                        clear(parent, 2);
                        clear(right,0);
                        parent -> farLeft = parent -> left;
                        parent -> farLeft -> parent = parent;
                        parent -> left = parent -> right;
                        parent -> right = parent -> farRight;
                        parent -> farRight = nullptr;
                        break;
                    }
                    if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[2] = new Process;
                        becomeKey(p -> processes[2], right -> processes[0]);
                        parent -> processes[0] = new Process;
                        becomeKey(parent -> processes[0], right -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[2]);
                        becomeKey(right -> processes[1], right -> processes[2]);
                        clear(parent, 2);
                        clear(right, 0);
                        clear(right, 2);
                        parent -> farLeft = parent -> left;
                        parent -> farLeft -> parent = parent;
                        parent -> left = parent -> right;
                        parent -> right = parent -> farRight;
                        parent -> farRight = nullptr;
                        break;
                    }
                    if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                        right -> processes[2] = new Process;
                        becomeKey(right -> processes[2], right -> processes[1]);
                        becomeKey(right -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[2]);
                        clear(parent, 2);
                        deleteNode(parent -> left);
                        parent -> left = nullptr;
                        parent -> left = parent -> right;
                        parent -> right = parent -> farRight;
                        parent -> farRight = nullptr;
                        break;
                    }
                }
                else {
                    if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], right -> processes[1]);
                        becomeKey(right -> processes[1], right -> processes[2]);
                        clear(right, 2);
                        break;
                    }
                    if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], right -> processes[0]);
                        clear(right, 0);
                        break;
                    }
                    if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[2] = new Process;
                        becomeKey(p -> processes[2], right -> processes[0]);
                        becomeKey(parent -> processes[1], right -> processes[1]);
                        becomeKey(right -> processes[1], right -> processes[2]);
                        clear(right, 0);
                        clear(right, 2);
                        break;
                    }
                    if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[2] = new Process;
                        becomeKey(p -> processes[2], right -> processes[1]);
                        clear(parent, 1);
                        clear(right, 1);
                        Node *a = right -> left;
                        Node *b = right -> right;
                        p -> farLeft = p -> left;
                        p -> left = p -> right;
                        p -> right = a;
                        p -> farRight = b;
                        if (a) a -> parent = p;
                        if (b) b -> parent = p;
                        right -> parent = nullptr;
                        parent -> right = nullptr;
                        break;
                    }
                }
            }
        }
        if (p -> parent -> right == p) {
            if (p -> parent -> farRight != nullptr) {
                Node *parent = p -> parent;
                Node *farRight = parent -> farRight;
                if (farRight -> processes[0] == nullptr && farRight -> processes[2] != nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[2]);
                    becomeKey(parent -> processes[2], farRight -> processes[1]);
                    becomeKey(farRight -> processes[1], farRight -> processes[2]);
                    clear(farRight, 2);
                    break;
                }
                if (farRight -> processes[0] != nullptr && farRight -> processes[2] == nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[2]);
                    becomeKey(parent -> processes[2], farRight -> processes[0]);
                    clear(farRight, 0);
                    break;
                }
                if (farRight -> processes[0] != nullptr && farRight -> processes[2] != nullptr) {
                    becomeKey(p -> processes[1], parent -> processes[2]);
                    becomeKey(parent -> processes[2], farRight -> processes[1]);
                    becomeKey(farRight -> processes[1], farRight -> processes[2]);
                    p -> processes[2] = new Process;
                    becomeKey(p -> processes[2], farRight -> processes[0]);
                    clear(farRight, 0);
                    clear(farRight,2);
                    break;
                }
                if (farRight -> processes[0] == nullptr && farRight -> processes[2] == nullptr) {
                    becomeKey(p -> processes[1],  parent -> processes[2]);
                    p -> processes[2] = new Process;
                    becomeKey(p -> processes[2], farRight -> processes[1]);
                    clear(parent, 2);
                    clear(farRight, 1);
                    parent -> farRight = nullptr;
                    deleteNode(farRight);
                    break;
                }
            }
            else {
                Node *parent = p -> parent;
                Node *left = parent -> left;
                if (parent -> farLeft != nullptr) {
                    if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        parent -> processes[2] = new Process;
                        becomeKey(parent -> processes[2], left -> processes[2]);
                        becomeKey(parent -> processes[1], parent -> processes[0]);
                        clear(parent, 0);
                        clear(left, 2);
                        parent -> farRight = parent -> right;
                        parent -> farRight -> parent = parent;
                        parent -> right = parent -> left;
                        parent -> left = parent -> farLeft;
                        parent -> farLeft = nullptr;
                        break;
                    }
                    if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        parent -> processes[2] = new Process;
                        becomeKey(parent -> processes[2], left -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[0]);
                        becomeKey(left -> processes[1], left -> processes[0]);
                        clear(parent, 0);
                        clear(left, 0);
                        parent -> farRight = parent -> right;
                        parent -> farRight -> parent = parent;
                        parent -> right = parent -> left;
                        parent -> left = parent -> farLeft;
                        parent -> farLeft = nullptr;
                        break;
                    }
                    if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[0] = new Process;
                        becomeKey(p -> processes[0], left -> processes[2]);
                        parent -> processes[2] = new Process;
                        becomeKey(parent -> processes[2], left -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[0]);
                        becomeKey(left -> processes[1], left -> processes[0]);
                        clear(parent, 0);
                        clear(left, 0);
                        clear(left, 2);
                        parent -> farRight = parent -> right;
                        parent -> farRight -> parent = parent;
                        parent -> right = parent -> left;
                        parent -> left = parent -> farLeft;
                        parent -> farLeft = nullptr;
                        break;
                    }
                    if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                        left -> processes[0] = new Process;
                        becomeKey(left -> processes[0], left -> processes[1]);
                        becomeKey(left -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], parent -> processes[0]);
                        clear(parent, 0);
                        clear(p, 1);
                        deleteNode(parent -> right);
                        parent -> right = nullptr;
                        parent -> right = parent -> left;
                        parent -> left = parent -> farLeft;
                        parent -> farLeft = nullptr;
                        break;
                    }
                }
                else {
                    if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], left -> processes[2]);
                        clear(left, 2);
                        break;
                    }
                    if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        becomeKey(parent -> processes[1], left -> processes[1]);
                        becomeKey(left -> processes[1], left -> processes[0]);
                        clear(left, 0);
                        break;
                    }
                    if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[0] = new Process;
                        becomeKey(p -> processes[0], left -> processes[2]);
                        becomeKey(parent -> processes[1], left -> processes[1]);
                        becomeKey(left -> processes[1], parent -> processes[0]);
                        clear(left, 0);
                        clear(left, 2);
                        break;
                    }
                    if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                        becomeKey(p -> processes[1], parent -> processes[1]);
                        p -> processes[0] = new Process;
                        becomeKey(p -> processes[0], left -> processes[1]);
                        clear(parent, 1);
                        clear(left, 1);
                        Node *a = left -> left;
                        Node *b = left -> right;
                        p -> farRight = p -> right;
                        p -> right = p -> left;
                        p -> left = a;
                        p -> farLeft = b;
                        if (a) a -> parent = p;
                        if (b) b -> parent = p;
                        left -> parent = nullptr;
                        parent -> left = nullptr;
                        break;
                    }
                }
            }
        }
    }
}

void deleteKey(Tree *tree, Process *process) {
    if (tree -> root == nullptr) return;
    Node *p = searchNodeWaitingTimeName(tree, process -> waitingTime, process -> name);
    if (p == nullptr) return;
    while (true) {
        if (p -> left == nullptr) {
            if (p -> processes[0]) {
                if (p -> processes[0] -> waitingTime == process -> waitingTime) {
                    clear(p, 0);
                    break;
                }
            }
            if (p -> processes[2]) {
                if (p -> processes[2] -> waitingTime == process -> waitingTime) {
                    clear(p, 2);
                    break;
                }
            }
            if (p -> processes[1] -> waitingTime == process -> waitingTime) {
                if (p -> processes[2]) {
                    becomeKey(p -> processes[1],p -> processes[2]);
                    clear(p, 2);
                    break;
                }
                if (p -> processes[0]) {
                    becomeKey(p -> processes[1],p -> processes[0]);
                    clear(p, 0);
                    break;
                }
                if (p -> processes[0] == nullptr && p -> processes[2] == nullptr) {
                    if (p == tree -> root) {
                        clear(p, 1);
                        tree -> root = nullptr;
                        break;
                    }
                    if (p -> parent -> farLeft == p) {
                        Node *parent = p -> parent;
                        Node *left = parent -> left;
                        if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                            becomeKey(p -> processes[1], p -> parent -> processes[0]);
                            becomeKey(parent -> processes[0], left -> processes[1]);
                            becomeKey(left -> processes[1], left -> processes[2]);
                            clear(left, 2);
                            break;
                        }
                        if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                            becomeKey(p -> processes[1], parent ->  processes[0]);
                            becomeKey(parent -> processes[0], left -> processes[0]);
                            clear(left, 0);
                            break;
                        }
                        if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                            becomeKey(p -> processes[1], parent -> processes[0]);
                            p -> processes[2] = new Process;
                            becomeKey(p -> processes[2], left -> processes[0]);
                            becomeKey(parent -> processes[0], left -> processes[1]);
                            becomeKey(left -> processes[1], left -> processes[2]);
                            clear(left, 0);
                            clear(left, 2);
                            break;
                        }
                        if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                            left -> processes[2] = new Process;
                            becomeKey(left -> processes[2], left -> processes[1]);
                            becomeKey(left -> processes[1], parent -> processes[0]);
                            clear(parent, 0);
                            clear(p, 1);
                            p -> parent = nullptr;
                            parent -> farLeft = nullptr;
                            break;
                        }
                    }
                    if (p -> parent -> farRight == p) {
                        Node *parent = p -> parent;
                        Node *right = parent -> right;
                        if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                            becomeKey(p -> processes[1], parent -> processes[2]);
                            becomeKey(parent -> processes[2], right -> processes[2]);
                            clear(right, 2);
                            break;
                        }
                        if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                            becomeKey(p -> processes[1], parent -> processes[2]);
                            becomeKey(parent -> processes[2], right -> processes[1]);
                            becomeKey(right -> processes[1], right -> processes[0]);
                            clear(right, 0);
                            break;
                        }
                        if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                            becomeKey(p -> processes[1], parent -> processes[2]);
                            p -> processes[0] = new Process;
                            becomeKey(p -> processes[0], right -> processes[2]);
                            becomeKey(parent -> processes[2], right -> processes[1]);
                            becomeKey(right -> processes[1], right -> processes[0]);
                            clear(right, 0);
                            clear(right, 2);
                            break;
                        }
                        if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                            right -> processes[0] = new Process;
                            becomeKey(right -> processes[0], right -> processes[1]);
                            becomeKey(right -> processes[1], parent -> processes[2]);
                            clear(parent, 2);
                            clear(p, 1);
                            p -> parent = nullptr;
                            parent -> farRight = nullptr;
                            break;
                        }
                    }
                    if (p -> parent -> left == p) {
                        if (p -> parent -> farLeft != nullptr) {
                            Node *parent = p -> parent;
                            Node *farLeft = parent -> farLeft;
                            if (farLeft -> processes[0] == nullptr && farLeft -> processes[2] != nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[0]);
                                becomeKey(parent -> processes[0], farLeft -> processes[2]);
                                clear(farLeft, 2);
                                break;
                            }
                            if (farLeft -> processes[0] != nullptr && farLeft -> processes[2] == nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[0]);
                                becomeKey(parent -> processes[0], farLeft -> processes[1]);
                                becomeKey(farLeft -> processes[1], farLeft -> processes[0]);
                                clear(farLeft, 0);
                                break;
                            }
                            if (farLeft -> processes[0] != nullptr && farLeft -> processes[2] != nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[0]);
                                p -> processes[0] = new Process;
                                becomeKey(p -> processes[0], farLeft -> processes[2]);
                                becomeKey(parent -> processes[0], farLeft -> processes[1]);
                                becomeKey(farLeft -> processes[1], farLeft -> processes[0]);
                                clear(farLeft, 0);
                                clear(farLeft, 2);
                                break;
                            }
                            if (farLeft -> processes[0] == nullptr && farLeft -> processes[2] == nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[0]);
                                p -> processes[0] = new Process;
                                becomeKey(p -> processes[0], farLeft -> processes[1]);
                                clear(farLeft, 1);
                                clear(parent, 0);
                                parent -> farLeft = nullptr;
                                deleteNode(farLeft);
                                break;
                            }
                        }
                        else {
                            Node *parent = p -> parent;
                            Node *right = parent -> right;
                            if (parent -> farRight != nullptr){
                                if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[2]);
                                    parent -> processes[0] = new Process;
                                    becomeKey(parent -> processes[0], right -> processes[1]);
                                    becomeKey(right -> processes[1], right -> processes[2]);
                                    clear(parent, 2);
                                    clear(right, 2);
                                    parent -> farLeft = parent -> left;
                                    parent -> farLeft -> parent = parent;
                                    parent -> left = parent -> right;
                                    parent -> right = parent -> farRight;
                                    parent -> farRight = nullptr;
                                    break;
                                }
                                if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[2]);
                                    parent -> processes[0] = new Process;
                                    becomeKey(parent -> processes[0], right -> processes[0]);
                                    clear(parent, 2);
                                    clear(right,0);
                                    parent -> farLeft = parent -> left;
                                    parent -> farLeft -> parent = parent;
                                    parent -> left = parent -> right;
                                    parent -> right = parent -> farRight;
                                    parent -> farRight = nullptr;
                                    break;
                                }
                                if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    p -> processes[2] = new Process;
                                    becomeKey(p -> processes[2], right -> processes[0]);
                                    parent -> processes[0] = new Process;
                                    becomeKey(parent -> processes[0], right -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[2]);
                                    becomeKey(right -> processes[1], right -> processes[2]);
                                    clear(parent, 2);
                                    clear(right, 0);
                                    clear(right, 2);
                                    parent -> farLeft = parent -> left;
                                    parent -> farLeft -> parent = parent;
                                    parent -> left = parent -> right;
                                    parent -> right = parent -> farRight;
                                    parent -> farRight = nullptr;
                                    break;
                                }
                                if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                                    right -> processes[2] = new Process;
                                    becomeKey(right -> processes[2], right -> processes[1]);
                                    becomeKey(right -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[2]);
                                    clear(parent, 2);
                                    deleteNode(parent -> left);
                                    parent -> left = nullptr;
                                    parent -> left = parent -> right;
                                    parent -> right = parent -> farRight;
                                    parent -> farRight = nullptr;
                                    break;
                                }
                            }
                            else {
                                if (right -> processes[0] == nullptr && right -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], right -> processes[1]);
                                    becomeKey(right -> processes[1], right -> processes[2]);
                                    clear(right, 2);
                                    break;
                                }
                                if (right -> processes[0] != nullptr && right -> processes[2] == nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], right -> processes[0]);
                                    clear(right, 0);
                                    break;
                                }
                                if (right -> processes[0] != nullptr && right -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    p -> processes[2] = new Process;
                                    becomeKey(p -> processes[2], right -> processes[0]);
                                    becomeKey(parent -> processes[1], right -> processes[1]);
                                    becomeKey(right -> processes[1], right -> processes[2]);
                                    clear(right, 0);
                                    clear(right, 2);
                                    break;
                                }
                                clear(p, 1);
                                if (right -> processes[0] == nullptr && right -> processes[2] == nullptr) {
                                    while (p != nullptr) {
                                        if (p -> processes[0] != nullptr  || p -> processes[1] != nullptr || p -> processes[2] != nullptr) break;
                                        Node* parent1 = p -> parent;
                                        merge(tree, p);
                                        if (parent1 == nullptr) break;
                                        p = parent1;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    if (p -> parent -> right == p) {
                        if (p -> parent -> farRight != nullptr) {
                            Node *parent = p -> parent;
                            Node *farRight = parent -> farRight;
                            if (farRight -> processes[0] == nullptr && farRight -> processes[2] != nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[2]);
                                becomeKey(parent -> processes[2], farRight -> processes[1]);
                                becomeKey(farRight -> processes[1], farRight -> processes[2]);
                                clear(farRight, 2);
                                break;
                            }
                            if (farRight -> processes[0] != nullptr && farRight -> processes[2] == nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[2]);
                                becomeKey(parent -> processes[2], farRight -> processes[0]);
                                clear(farRight, 0);
                                break;
                            }
                            if (farRight -> processes[0] != nullptr && farRight -> processes[2] != nullptr) {
                                becomeKey(p -> processes[1], parent -> processes[2]);
                                becomeKey(parent -> processes[2], farRight -> processes[1]);
                                becomeKey(farRight -> processes[1], farRight -> processes[2]);
                                p -> processes[2] = new Process;
                                becomeKey(p -> processes[2], farRight -> processes[0]);
                                clear(farRight, 0);
                                clear(farRight,2);
                                break;
                            }
                            if (farRight -> processes[0] == nullptr && farRight -> processes[2] == nullptr) {
                                becomeKey(p -> processes[1],  parent -> processes[2]);
                                p -> processes[2] = new Process;
                                becomeKey(p -> processes[2], farRight -> processes[1]);
                                clear(parent, 2);
                                clear(farRight, 1);
                                parent -> farRight = nullptr;
                                deleteNode(farRight);
                                break;
                            }
                        }
                        else {
                            Node *parent = p -> parent;
                            Node *left = parent -> left;
                            if (parent -> farLeft != nullptr) {
                                if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    parent -> processes[2] = new Process;
                                    becomeKey(parent -> processes[2], left -> processes[2]);
                                    becomeKey(parent -> processes[1], parent -> processes[0]);
                                    clear(parent, 0);
                                    clear(left, 2);
                                    parent -> farRight = parent -> right;
                                    parent -> farRight -> parent = parent;
                                    parent -> right = parent -> left;
                                    parent -> left = parent -> farLeft;
                                    parent -> farLeft = nullptr;
                                    break;
                                }
                                if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    parent -> processes[2] = new Process;
                                    becomeKey(parent -> processes[2], left -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[0]);
                                    becomeKey(left -> processes[1], left -> processes[0]);
                                    clear(parent, 0);
                                    clear(left, 0);
                                    parent -> farRight = parent -> right;
                                    parent -> farRight -> parent = parent;
                                    parent -> right = parent -> left;
                                    parent -> left = parent -> farLeft;
                                    parent -> farLeft = nullptr;
                                    break;
                                }
                                if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    p -> processes[0] = new Process;
                                    becomeKey(p -> processes[0], left -> processes[2]);
                                    parent -> processes[2] = new Process;
                                    becomeKey(parent -> processes[2], left -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[0]);
                                    becomeKey(left -> processes[1], left -> processes[0]);
                                    clear(parent, 0);
                                    clear(left, 0);
                                    clear(left, 2);
                                    parent -> farRight = parent -> right;
                                    parent -> farRight -> parent = parent;
                                    parent -> right = parent -> left;
                                    parent -> left = parent -> farLeft;
                                    parent -> farLeft = nullptr;
                                    break;
                                }
                                if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                                    left -> processes[0] = new Process;
                                    becomeKey(left -> processes[0], left -> processes[1]);
                                    becomeKey(left -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], parent -> processes[0]);
                                    clear(parent, 0);
                                    clear(p, 1);
                                    deleteNode(parent -> right);
                                    parent -> right = nullptr;
                                    parent -> right = parent -> left;
                                    parent -> left = parent -> farLeft;
                                    parent -> farLeft = nullptr;
                                    break;
                                }
                            }
                            else {
                                if (left -> processes[0] == nullptr && left -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], left -> processes[2]);
                                    clear(left, 2);
                                    break;
                                }
                                if (left -> processes[0] != nullptr && left -> processes[2] == nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    becomeKey(parent -> processes[1], left -> processes[1]);
                                    becomeKey(left -> processes[1], left -> processes[0]);
                                    clear(left, 0);
                                    break;
                                }
                                if (left -> processes[0] != nullptr && left -> processes[2] != nullptr) {
                                    becomeKey(p -> processes[1], parent -> processes[1]);
                                    p -> processes[0] = new Process;
                                    becomeKey(p -> processes[0], left -> processes[2]);
                                    becomeKey(parent -> processes[1], left -> processes[1]);
                                    becomeKey(left -> processes[1], parent -> processes[0]);
                                    clear(left, 0);
                                    clear(left, 2);
                                    break;
                                }
                                p -> processes[1] = nullptr;
                                if (left -> processes[0] == nullptr && left -> processes[2] == nullptr) {
                                    while (p != nullptr) {
                                        if (p -> processes[0] != nullptr  || p -> processes[1] != nullptr || p -> processes[2] != nullptr) break;
                                        Node* parent1 = p -> parent;
                                        merge(tree, p);
                                        if (p -> processes[0] != nullptr  || p -> processes[1] != nullptr || p -> processes[2] != nullptr) break;
                                        if (parent1 == nullptr) break;
                                        p = parent1;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        else {
            Node *succ = findSucc(p, process -> waitingTime);
            Process *that = new Process;
            if (succ -> processes[0]) that = succ -> processes[0];
            else that = succ -> processes[1];
            Process *curr = new Process;
            if (p -> processes[0] != nullptr) {
                if (p -> processes[0] -> waitingTime == process -> waitingTime) {
                    becomeKey(curr, p -> processes[0]);
                    becomeKey(p -> processes[0], that);
                    becomeKey(that, curr);
                    p = succ;
                    delete curr;
                    continue;
                }
            }
            if (p -> processes[1] -> waitingTime == process -> waitingTime) {
                becomeKey(curr, p -> processes[1]);
                becomeKey(p -> processes[1], that);
                becomeKey(that, curr);
                p = succ;
                delete curr;
                continue;
            }
            if (p -> processes[2] != nullptr) {
                if (p -> processes[2] -> waitingTime == process -> waitingTime) {
                    becomeKey(curr, p -> processes[2]);
                    becomeKey(p -> processes[2], that);
                    becomeKey(that, curr);
                    p = succ;
                    delete curr;
                    continue;
                }
            }
        }
    }
}

Tree* createTreeFile(string &filename) {
    vector <string*> lines = loadListFile(filename);
    Tree *tree = createTree();
    for (int i = 0; i < lines.size(); i++) {
        Process *newProcess = new Process;
        newProcess -> name = lines[i][0];
        newProcess -> timeToComplete  = stod(lines[i][1]);
        newProcess -> maximumWaitingTime = stoi(lines[i][2]);
        insertKey(tree, newProcess);
    }
    return tree;
}

Tree* createTreeInput() {
    Tree* tree = new Tree;
    tree->root = nullptr;
    cout << "Unesite ime, vreme izvrsavanja i maksimalno vreme cekanja procesa. Ukoliko ste gotovi sa unosom unesite: Gotovo" << endl;
    while (true) {
        Process* p = new Process;
        cin >> p -> name;
        if (p -> name == "Gotovo") {
            delete p;
            break;
        }
        cin >> p -> timeToComplete >> p -> maximumWaitingTime;
        insertKey(tree, p);
    }
    return tree;
}

//level order algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 135. strana
int getTreeHeight(Tree* tree) {
    if (!tree || !tree->root) return -1;
    int height = -1;
    queue <Node*> q;
    q.push(tree->root);
    while (!q.empty()) {
        int level_size = q.size();
        for (int i = 0; i < level_size; ++i) {
            Node* next = q.front();
            q.pop();
            if (next -> farLeft) q.push(next -> farLeft);
            if (next -> left) q.push(next -> left);
            if (next -> right) q.push(next -> right);
            if (next -> farRight) q.push(next -> farRight);
        }
        height++;
    }
    return height;
}

//level order algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 135. strana
void printTreeLevel(Tree* tree) {
    if (!tree -> root) return;
    queue< Node*> q;
    q.push(tree -> root);
    const char* RED = "\033[31m";
    const char* RESET = "\033[0m";
    while (!q.empty()) {
        int level_size = q.size();
        for (int i = 0; i < level_size; ++i) {
            Node* next = q.front();
            q.pop();
            cout << "[";
            if (next -> processes[0]) cout << RED << next -> processes[0] -> waitingTime << RESET << " ";
            cout << next -> processes[1]-> waitingTime;
            if (next -> processes[2]) cout << " " << RED << next -> processes[2] -> waitingTime << RESET;
            cout << "]    ";
            if (next -> farLeft) q.push(next -> farLeft);
            if (next -> left) q.push(next -> left);
            if (next -> right) q.push(next -> right);
            if (next -> farRight) q.push(next -> farRight);
        }
        cout << '\n';
    }
}

//level order algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 135. strana
void printBinaryTree(Tree *tree) {
    if (!tree -> root) return;
    queue< Node*> q;
    q.push(tree -> root);
    const char* RED = "\033[31m";
    const char* RESET = "\033[0m";
    while (!q.empty()) {
        int level_size = q.size();
        for (int i = 0; i < level_size; ++i) {
            Node* next = q.front();
            q.pop();
            if (next -> processes[0]) cout << RED << next -> processes[0] -> waitingTime << RESET << " ";
            cout << next -> processes[1]-> waitingTime << " ";
            if (next -> processes[2]) cout << " " << RED << next -> processes[2] -> waitingTime << RESET << " ";
            if (next -> farLeft) q.push(next -> farLeft);
            if (next -> left) q.push(next -> left);
            if (next -> right) q.push(next -> right);
            if (next -> farRight) q.push(next -> farRight);
        }
        cout << '\n';
    }
}

Node* findFarLeft(Tree *tree, int &i) {
    if (!tree || !tree -> root) return nullptr;
    Node *p = tree -> root;
    while (p -> farLeft != nullptr) {
        p = p -> farLeft;
    }
    if (p -> processes[0]) i = 0;
    else i = 1;
    return p;
}


//level order algoritam, knjiga ,,Algoritmi i strukture podataka" Mila Tomaševića, 135. strana
void updateTree(Tree *tree) {
    queue <Node*> q;
    vector <Node*> v;
    int timeSlice = 10;
    int i, j, time, time1;
    Node *p = findFarLeft(tree, i);
    if (p == nullptr) return;
    time1 = p -> processes[i] -> timeToComplete - p -> processes[i] -> executionTime;
    if (time1 < timeSlice) time = time1;
    else time = timeSlice;
    p -> processes[i] -> executionTime += time;
    Process* tmp = new Process;
    becomeKey(tmp, p -> processes[i]);
    deleteKey(tree, p -> processes[i]);
    if (tmp -> executionTime < tmp -> timeToComplete) insertKey(tree, tmp);
    Node *next = tree -> root;
    if (!next) return;
    q.push(next);
    while (!q.empty()) {
        int level_size = q.size();
        for (j = 0; j < level_size; ++j) {
            next = q.front();
            q.pop();
            v.push_back(next);
            if (next -> farLeft) q.push(next -> farLeft);
            if (next -> left) q.push(next -> left);
            if (next -> right) q.push(next -> right);
            if (next -> farRight) q.push(next -> farRight);
        }
    }
    for (j = 0; j < v.size(); j++) {
        if (v[j] -> processes[0]) {
            v[j] -> processes[0] -> waitingTime += time;
            if (v[j] -> processes[0] -> waitingTime >= v[j] -> processes[0] -> maximumWaitingTime) {
                v[j] -> processes[0] -> waitingTime -= v[j] -> processes[0] -> maximumWaitingTime;
                Process* tmp = new Process;
                becomeKey(tmp, v[j] -> processes[0]);
                deleteKey(tree, v[j] -> processes[0]);
                insertKey(tree, tmp);
            }
        }
        if (v[j] -> processes[1]) {
            v[j] -> processes[1] -> waitingTime += time;
            if (v[j] -> processes[1] -> waitingTime >= v[j] -> processes[1] -> maximumWaitingTime) {
                v[j] -> processes[1] -> waitingTime -= v[j] -> processes[1] -> maximumWaitingTime;
                Process* tmp = new Process;
                becomeKey(tmp, v[j] -> processes[1]);
                deleteKey(tree, v[j] -> processes[1]);
                insertKey(tree, tmp);
            }
        }
        if (v[j] -> processes[2]) {
            v[j] -> processes[2] -> waitingTime += time;
            if (v[j] -> processes[2] -> waitingTime >= v[j] -> processes[2] -> maximumWaitingTime) {
                v[j] -> processes[2] -> waitingTime -= v[j] -> processes[2] -> maximumWaitingTime;
                Process* tmp = new Process;
                becomeKey(tmp, v[j] -> processes[2]);
                deleteKey(tree, v[j] -> processes[2]);
                insertKey(tree, tmp);
            }
        }
    }
}

int main() {
    system("cls");
    int number;
    Tree *tree = nullptr;
    while (true) {
        cout << "Odaberite neku od narednih opcija:" << endl;
        cout << "1. Kreiranje stabla iz input-a." << endl;
        cout << "2. Kreiranje stabla iz fajla." << endl;
        cout << "3. Pretraga na zadato vreme cekanja" << endl;
        cout << "4. Pretraga na maksimalno vreme cekanja" << endl;
        cout << "5. Umetanje procesa u prioritetni red." << endl;
        cout << "6. Brisanje procesa iz prioritetnog reda." << endl;
        cout << "7. Citanje i manipulacija nad pojedinacnim procesima." << endl;
        cout << "8. Prikazati jedan korak simulacije." << endl;
        cout << "9. Ispisivanje stabla." << endl;
        cout << "10. Unistavanje stabla." << endl;
        cout << "11. Kraj programa." << endl;
        cout << "Unesite opciju: ";
        cin >> number;
        switch (number) {
            case 1: {
                if (tree) deleteTree(tree);
                int i = 0;
                tree = createTreeInput();
                break;
            }
            case 2: {
                if (tree) deleteTree(tree);
                string filename;
                cout << "Enter the file name: ";
                cin >> filename;
                tree = createTreeFile(filename);
                break;
            }
            case 3: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                cout << "Unesite vreme cekanja za proces koji zelite da pretrazite: ";
                int key;
                cin >> key;
                Node *p = searchNodeWaitingTime(tree, key);
                if (p == nullptr) {
                    cout << "Pretrazivan proces po datom kljucu ne postoji u stablu.";
                    break;
                }
                Process *q = new Process;
                if (p -> processes[0]) {
                    if (p -> processes[0] -> waitingTime == key) q = p -> processes[0];
                }
                if (p -> processes[1] -> waitingTime == key) q = p -> processes[1];
                if (p -> processes[2]) {
                    if (p -> processes[2] -> waitingTime == key) q = p -> processes[2];
                }
                if (q) cout << "Pretrazen proces je: " + q -> name + " " + to_string(q -> timeToComplete) + " " + to_string(q -> maximumWaitingTime) + " " + to_string(q -> waitingTime) + to_string(q -> executionTime) + "." << endl;
                break;
                }
            case 4: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                cout << "Unesite maksimalno vreme cekanja za proces koji zelite da pretrazite: ";
                int key;
                cin >> key;
                Node *p = searchNodeMaximumWaitingTime(tree, key);
                if (p == nullptr) {
                    cout << "Pretrazivan proces po datom kljucu ne postoji u stablu.";
                    break;
                }
                Process *q = new Process;
                if (p -> processes[0]) {
                    if (p -> processes[0] -> maximumWaitingTime == key) q = p -> processes[0];
                }
                if (p -> processes[1] -> maximumWaitingTime == key) q = p -> processes[1];
                if (p -> processes[2]) {
                    if (p -> processes[2] -> maximumWaitingTime == key) q = p -> processes[2];
                }
                if (q) cout << "Pretrazen proces je: " + q -> name + " " + to_string(q -> timeToComplete) + " " + to_string(q -> maximumWaitingTime) + " " + to_string(q -> waitingTime) + to_string(q -> executionTime) + "." << endl;
                break;
            }
            case 5: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                cout << "Unesite ime, vreme izvrsavanja i maksimalno vreme cekanja procesa. Ukoliko ste gotovi sa unosom unesite: Gotovo" << endl;
                while (true) {
                    Process* p = new Process;
                    cin >> p-> name;
                    if (p->name == "Gotovo") {
                        delete p;
                        break;
                    }
                    cin >> p -> timeToComplete >> p -> maximumWaitingTime;
                    insertKey(tree, p);
                }
                break;
            }
            case 6: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                cout << "Unesite vreme izvrsavanja procesa: " << endl;
                Process* p = new Process;
                cin >> p -> waitingTime;
                deleteKey(tree, p);
                delete p;
                break;
            }
            case 7: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                cout << "Unesite vreme cekanja za proces koji zelite da pretrazite: ";
                int key;
                cin >> key;
                Node *p = searchNodeWaitingTime(tree, key);
                if (p == nullptr) {
                    cout << "Pretrazivan proces po datom kljucu ne postoji u stablu.";
                    break;
                }
                Process *q = new Process;
                if (p -> processes[0]) {
                    if (p -> processes[0] -> waitingTime == key) q = p -> processes[0];
                }
                if (p -> processes[1] -> waitingTime == key) q = p -> processes[1];
                if (p -> processes[2]) {
                    if (p -> processes[2] -> waitingTime == key) q = p -> processes[2];
                }
                if (q) cout << "Pretrazen proces je: " + q -> name + " " + to_string(q -> timeToComplete) + " " + to_string(q -> maximumWaitingTime) + " " + to_string(q -> waitingTime) + to_string(q -> executionTime) + "." << endl;
                cout << "Unesite novo ime procesa: ";
                cin >> q -> name;
                cout << "Unesite novo maksimalno vreme cekanja procesa: ";
                cin >> q -> maximumWaitingTime;
                cout << "Unesite novo vreme izvrsavanja procesa: ";
                cin >> q -> executionTime;
                cout << "Unesite novo vreme za za zavrsetak procea: ";
                cin >> q -> timeToComplete;
                break;
            }
            case 8: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                updateTree(tree);
                printTreeLevel(tree);
                break;
            }
            case 9: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                printTreeLevel(tree);
                printBinaryTree(tree);
                break;
            }
            case 10: {
                if (!tree) {
                    cout << "Molim Vas da kreirate stablo." << endl;
                    break;
                }
                deleteTree(tree);
                cout << "Kraj programa. Hvala Vam!";
                return 0;
            }
            case 11: {
                cout << "Kraja programa. Hvala Vam!";
                if (!tree) deleteTree(tree);
                return 0;
            }
        }
    }
}