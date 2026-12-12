#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

#define MAX_LEVEL 4

// Skip List Node
struct Node
{
    int key;
    Node *forward[MAX_LEVEL + 1];

    Node(int value)
    {
        key = value;

        for(int i = 0; i <= MAX_LEVEL; i++)
            forward[i] = NULL;
    }
};

// Skip List Class
class SkipList
{
    Node *header;
    int level;

    int randomLevel()
    {
        int lvl = 0;

        while(rand() % 2 == 0 && lvl < MAX_LEVEL)
            lvl++;

        return lvl;
    }

public:

    SkipList()
    {
        level = 0;
        header = new Node(-1);
    }

    // Insert operation
    void insert(int key)
    {
        Node *update[MAX_LEVEL + 1];
        Node *current = header;

        for(int i = level; i >= 0; i--)
        {
            while(current->forward[i] != NULL &&
                  current->forward[i]->key < key)
            {
                current = current->forward[i];
            }

            update[i] = current;
        }

        current = current->forward[0];

        if(current != NULL && current->key == key)
        {
            cout << "Element already exists\n";
            return;
        }

        int newLevel = randomLevel();

        if(newLevel > level)
        {
            for(int i = level + 1; i <= newLevel; i++)
                update[i] = header;

            level = newLevel;
        }

        Node *newNode = new Node(key);

        for(int i = 0; i <= newLevel; i++)
        {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }

        cout << "Element inserted successfully\n";
    }

    // Search operation
    bool search(int key)
    {
        Node *current = header;

        for(int i = level; i >= 0; i--)
        {
            while(current->forward[i] != NULL &&
                  current->forward[i]->key < key)
            {
                current = current->forward[i];
            }
        }

        current = current->forward[0];

        return current != NULL && current->key == key;
    }

    // Delete operation
    void remove(int key)
    {
        Node *update[MAX_LEVEL + 1];
        Node *current = header;

        for(int i = level; i >= 0; i--)
        {
            while(current->forward[i] != NULL &&
                  current->forward[i]->key < key)
            {
                current = current->forward[i];
            }

            update[i] = current;
        }

        current = current->forward[0];

        if(current == NULL || current->key != key)
        {
            cout << "Element not found\n";
            return;
        }

        for(int i = 0; i <= level; i++)
        {
            if(update[i]->forward[i] != current)
                break;

            update[i]->forward[i] = current->forward[i];
        }

        delete current;

        while(level > 0 && header->forward[level] == NULL)
            level--;

        cout << "Element deleted successfully\n";
    }

    // Display operation
    void display()
    {
        cout << "\nSkip List:\n";

        for(int i = level; i >= 0; i--)
        {
            Node *current = header->forward[i];

            cout << "Level " << i << ": ";

            while(current != NULL)
            {
                cout << current->key << " ";
                current = current->forward[i];
            }

            cout << endl;
        }
    }
};

// AVL Tree Node
struct AVLNode
{
    int key, height;
    AVLNode *left, *right;

    AVLNode(int value)
    {
        key = value;
        height = 1;
        left = right = NULL;
    }
};

int height(AVLNode *node)
{
    if(node == NULL)
        return 0;

    return node->height;
}

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

// Right rotation
AVLNode* rightRotate(AVLNode *y)
{
    AVLNode *x = y->left;
    AVLNode *t = x->right;

    x->right = y;
    y->left = t;

    y->height = maxValue(height(y->left),
                         height(y->right)) + 1;

    x->height = maxValue(height(x->left),
                         height(x->right)) + 1;

    return x;
}

// Left rotation
AVLNode* leftRotate(AVLNode *x)
{
    AVLNode *y = x->right;
    AVLNode *t = y->left;

    y->left = x;
    x->right = t;

    x->height = maxValue(height(x->left),
                         height(x->right)) + 1;

    y->height = maxValue(height(y->left),
                         height(y->right)) + 1;

    return y;
}

// Balance factor
int getBalance(AVLNode *node)
{
    if(node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}

// AVL Insert
AVLNode* insertAVL(AVLNode *root, int key)
{
    if(root == NULL)
        return new AVLNode(key);

    if(key < root->key)
        root->left = insertAVL(root->left, key);

    else if(key > root->key)
        root->right = insertAVL(root->right, key);

    else
        return root;

    root->height = 1 + maxValue(height(root->left),
                                height(root->right));

    int balance = getBalance(root);

    if(balance > 1 && key < root->left->key)
        return rightRotate(root);

    if(balance < -1 && key > root->right->key)
        return leftRotate(root);

    if(balance > 1 && key > root->left->key)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if(balance < -1 && key < root->right->key)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// AVL Search
bool searchAVL(AVLNode *root, int key)
{
    if(root == NULL)
        return false;

    if(root->key == key)
        return true;

    if(key < root->key)
        return searchAVL(root->left, key);

    return searchAVL(root->right, key);
}

int main()
{
    srand(time(0));

    SkipList s;
    AVLNode *root = NULL;

    int choice, value;

    do
    {
        cout << "\n--- MENU ---";
        cout << "\n1. Insert into Skip List";
        cout << "\n2. Search in Skip List";
        cout << "\n3. Delete from Skip List";
        cout << "\n4. Display Skip List";
        cout << "\n5. Insert into AVL Tree";
        cout << "\n6. Search in AVL Tree";
        cout << "\n7. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                s.insert(value);
                root = insertAVL(root, value);
                break;

            case 2:
                cout << "Enter value: ";
                cin >> value;

                if(s.search(value))
                    cout << "Element found in Skip List\n";
                else
                    cout << "Element not found in Skip List\n";
                break;

            case 3:
                cout << "Enter value: ";
                cin >> value;
                s.remove(value);
                break;

            case 4:
                s.display();
                break;

            case 5:
                cout << "Enter value: ";
                cin >> value;
                root = insertAVL(root, value);
                cout << "Element inserted into AVL Tree\n";
                break;

            case 6:
                cout << "Enter value: ";
                cin >> value;

                if(searchAVL(root, value))
                    cout << "Element found in AVL Tree\n";
                else
                    cout << "Element not found in AVL Tree\n";
                break;

            case 7:
                cout << "Program ended\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while(choice != 7);

    return 0;
}
