#include <iostream>
#include <iomanip>
#include <climits>
using namespace std;

struct node 
{
    int info;
    int size;
    node *left, *right;
};

class bin_search_tree 
{
private:
    node *ptr;
    bool isBSTh(node *ptr, int minVal, int maxVal, int &actualsize)
    {
        if (ptr == NULL)
        {
            actualsize = 0;
            return true;
        }

        if (ptr->info <= minVal || ptr->info >= maxVal)
            return false;
        int leftsize = 0;
        int rightsize = 0;

        if (!isBSTh(ptr->left, minVal, ptr->info, leftsize))
            return false;
        if (!isBSTh(ptr->right, ptr->info, maxVal, rightsize))
            return false;

        actualsize = 1 + leftsize + rightsize;
        if (ptr->size != actualsize)
            return false;

        return true;
    }

public:
    node *root;
    int number;

    bin_search_tree();
    bool b_search_tree(node *ptr);
    void in_order(node *ptr);

    void pre_order(node *ptr);
    void search(int key);
    void deleteKey(int key, bool useSuccessor);
    int select(int i);
    int rank(int x);
    int countRange(int lo, int hi);
    unsigned long long orders(node *ptr);
    bool isBST();
    void badSwaps(int &firstA, int &firstB);
};

bin_search_tree::bin_search_tree() 
{
    root = ptr = NULL;
    number = 0;
}

bool bin_search_tree::b_search_tree(node *ptr) 
{
    if (root == NULL) 
    {
        ptr = new node;
        ptr->info = number;
        ptr->size = 1;
        
        ptr->left = NULL;
        ptr->right = NULL;
        root = ptr;
        return true;
    }

    if (ptr->info == number) 
        return false;

    if (ptr->info > number) 
    {
        if (ptr->left != NULL) 
        {
            if (b_search_tree(ptr->left)) 
            {
                ptr->size++;
                return true;
            }
            return false;
        }
        else 
        {
            ptr->left = new node;
            ptr->left->info = number;
            ptr->left->size = 1;
            
            ptr->left->left = NULL;
            ptr->left->right = NULL;
            ptr->size++;
            return true;
        }
    }

    if (ptr->info < number) 
    {
        if (ptr->right != NULL) 
        {
            if (b_search_tree(ptr->right)) 
            {
                ptr->size++;
                return true;
            }
            return false;
        }
        else 
        {
            ptr->right = new node;
            ptr->right->info = number;
            ptr->right->size = 1;
            
            ptr->right->left = NULL;
            ptr->right->right = NULL;
            ptr->size++;
            return true;
        }
    }
    return false;
}

void bin_search_tree::in_order(node *ptr) 
{
    if (root == NULL) 
    {
        cout << " Tree is empty.\n";
        return;
    }

    if (ptr->left != NULL)
        in_order(ptr->left);
    cout << ptr->info << " ";
    if (ptr->right != NULL)
        in_order(ptr->right);
}

void bin_search_tree::pre_order(node *ptr) 
{
    if (ptr == NULL) 
        return;
    cout << ptr->info << ":" << ptr->size << " ";
    pre_order(ptr->left);
    pre_order(ptr->right);
}

void bin_search_tree::search(int key) 
{
    cout << "SEARCH " << key << ": ";
    node *curr = root;

    while (curr != NULL) 
    {
        cout << curr->info << " ";

        if (key == curr->info) 
        {
            cout << "FOUND\n";
            return;
        }
        else if (key < curr->info) 
            curr = curr->left;
        else 
            curr = curr->right;
    }

    cout << "NOT FOUND\n";
}

void bin_search_tree::deleteKey(int key, bool useSuccessor) 
{
    node *parent = NULL;
    node *curr = root;
    node *path[100];
    int pathLen = 0;
    while (curr != NULL && curr->info != key) 
    {
        path[pathLen++] = curr;
        parent = curr;

        if (key < curr->info)
            curr = curr->left;
        else
            curr = curr->right;
    }

    if (curr == NULL) return;
    int caseNum = 0;
    int repKey = -1;

    if (curr->left != NULL && curr->right != NULL) 
    {
        caseNum = 3;
        path[pathLen++] = curr;
        node *repParent = curr;
        node *rep = NULL;

        if (useSuccessor) 
        {
            rep = curr->right;
            while (rep->left != NULL) 
            {
                path[pathLen++] = rep;
                repParent = rep;
                rep = rep->left;
            }
        }
        else 
        {
            rep = curr->left;
            while (rep->right != NULL) 
            {
                path[pathLen++] = rep;
                repParent = rep;
                rep = rep->right;
            }
        }
        repKey = rep->info;
        curr->info = repKey;

        parent = repParent;
        curr = rep;
    }

    node *child = (curr->left != NULL) ? curr->left : curr->right;
    if (caseNum == 0) 
        caseNum = (child == NULL) ? 1 : 2;

    if (parent == NULL) 
        root = child;
    else if (parent->left == curr) 
        parent->left = child;
    else 
        parent->right = child;
    delete curr;

    for (int i = 0; i < pathLen; i++) 
        path[i]->size--;

    cout<<"DELETE " << key << " CASE " << caseNum;
    if (caseNum == 3) 
        cout<<" REPLACED BY " << repKey;

    cout<<endl;
}

int bin_search_tree::select(int i) 
{
    node *curr = root;
    while (curr != NULL) 
    {
        int leftSize = (curr->left != NULL)? curr->left->size : 0;

        if (i == leftSize + 1) 
            return curr->info;
        else if (i <= leftSize) 
            curr = curr->left;
        else 
        {
            i = i - (leftSize + 1);
            curr = curr->right;
        }
    }
    return -1;
}

int bin_search_tree::rank(int x) 
{
    int count = 0;
    node *curr = root;

    while (curr != NULL) 
    {
        int leftSize = (curr->left != NULL)? curr->left->size : 0;
        if (x <= curr->info) 
            curr = curr->left;
        else 
        {
            count += leftSize + 1;
            curr = curr->right;
        }
    }
    return count;
}

int bin_search_tree::countRange(int lo, int hi) 
{
    if (lo > hi) return 0;
    return rank(hi + 1) - rank(lo);
}

unsigned long long bin_search_tree::orders(node *ptr) 
{
    if (ptr == NULL) return 1ULL;
    int lSize = (ptr->left != NULL)? ptr->left->size : 0;
    int rSize = (ptr->right != NULL)? ptr->right->size : 0;

    int n = lSize + rSize;
    int r = (lSize < rSize)? lSize : rSize;
    unsigned long long comb = 1;

    for (int i = 1; i <= r; i++) 
    {
        comb = comb*(n - i + 1) / i;
    }
    return comb*orders(ptr->left)*orders(ptr->right);
}


bool bin_search_tree::isBST()
{
    int totalSize = 0;
    return isBSTh(root, INT_MIN, INT_MAX, totalSize);
}

void bin_search_tree::badSwaps(int &firstA, int &firstB) 
{
    firstA = -1;
    firstB = -1;
    if (root == NULL) 
    {
        cout<<"BAD SWAPS: 0"<<endl;
        return;
    }
    node *nodes[100];
    int n = 0;
    node *stk[100];
    int top = -1;
    node *curr = root;

    while (curr != NULL || top >= 0) 
    {
        while (curr != NULL) 
        {
            stk[++top] = curr;
            curr = curr->left;
        }

        curr = stk[top--];
        nodes[n++] = curr;
        curr = curr->right;
    }

    int badCount = 0;

    for (int i = 0; i < n; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            int tmp = nodes[i]->info;

            nodes[i]->info = nodes[j]->info;
            nodes[j]->info = tmp;
            bool slideOk = true;
            for (int k = 0; k < n; k++) 
            {
                if (nodes[k]->left != NULL && nodes[k]->left->info >= nodes[k]->info) 
                {
                    slideOk = false;
                    break;
                }

                if (nodes[k]->right != NULL && (nodes[k]->right->info <= nodes[k]->info)) 
                {
                    slideOk = false;
                    break;
                }
            }

            if (slideOk) 
            {
                badCount++;
                if (firstA == -1) 
                {
                    firstA = nodes[j]->info;
                    firstB = nodes[i]->info;
                }
            }

            tmp = nodes[i]->info;
            nodes[i]->info = nodes[j]->info;
            nodes[j]->info = tmp;
        }
    }
    cout<<"BAD SWAPS: " << badCount;

    if (firstA != -1) 
        cout<<" FIRST " << firstA << " " << firstB;
    cout<<endl;
}

void generateKeys(int R, int keys[], int n) 
{
    int s = R + 1;
    int count = 0;

    while (count < n) 
    {
        s = (s * 7) % 10007;

        int k = 10 + s % 90;
        bool used = false;

        for (int j = 0; j < count; j++) 
        {
            if (keys[j] == k) used = true;
        }

        if (!used) keys[count++] = k;
    }
}

int main() 
{
    bin_search_tree test0;
    int test0Keys[16] = {7, 6, 10, 1, 8, 15, 5, 9, 13, 16, 3, 11, 14, 2, 4, 12};
    for (int idx = 0; idx < 16; idx++) 
    {
        test0.number = test0Keys[idx];
        test0.b_search_tree(test0.root);
    }

    cout<<"TESTO PREORDER: ";
    test0.pre_order(test0.root);
    cout<<endl;

    cout<<"TESTO ORDERS: " << test0.orders(test0.root) <<endl;

    cout<<"TESTO ";
    test0.deleteKey(4, true);
    cout<<"TESTO PREORDER: ";
    test0.pre_order(test0.root);
    cout<<endl;

    cout<<"TESTO ";
    test0.deleteKey(5, true);
    cout<<"TESTO PREORDER: ";
    test0.pre_order(test0.root);
    cout<<endl;

    cout<<"TESTO ";
    test0.deleteKey(10, true);
    cout<<"TESTO PREORDER: ";
    test0.pre_order(test0.root);
    cout<<endl;

    int R = 53;
    int D1 = 75;
    int D2 = 39;
    int D3 = 28;
    bool useSuccessor = (R % 2 == 0);

    int keys[13];
    generateKeys(R, keys, 13);
    int S1 = keys[2] + 1;

    while (true) 
    {
        bool exists = false;
        for (int k = 0; k < 13; k++) 
        {
            if (keys[k] == S1) exists = true;
        }

        if (!exists) break;
        S1++;
    }

    int i_val = (R % 13) + 1;
    int j_val = (R % 10) + 1;

    int lo = (keys[1] < keys[4])? keys[1] : keys[4];
    int hi = (keys[1] > keys[4])? keys[1] : keys[4];

    bin_search_tree obj;
    for (int idx = 0; idx < 13; idx++) 
    {
        obj.number = keys[idx];
        obj.b_search_tree(obj.root);
    }

    cout<<"ROLL " << setfill('0') << setw(4) <<R<< " RULE " << (useSuccessor? "successor" : "predecessor")<<endl;
    cout << "KEYS: ";

    for (int idx = 0; idx < 13; idx++) 
    {
        cout << keys[idx] << (idx < 12 ? " " : "");
    }

    cout<<endl<<"PREORDER: ";
    obj.pre_order(obj.root);

    cout<<endl<<"ORDERS: " << obj.orders(obj.root) <<endl;
    cout<<"ISBST: " << (obj.isBST() ? "YES" : "NO") << endl;
    obj.number = keys[0];

    bool inserted = obj.b_search_tree(obj.root);

    cout<<"INSERT " << keys[0] << ": "<< (inserted ? "OK" : "DUPLICATE") <<endl;
    cout<<"PREORDER: ";
    obj.pre_order(obj.root);
    cout<<endl;

    int swapA = -1, swapB = -1;
    obj.badSwaps(swapA, swapB);

    if (swapA != -1 && swapB != -1) 
    {
        node *nodeA = NULL, *nodeB = NULL;
        node *curr = obj.root;

        while (curr != NULL) 
        {
            if (curr->info == swapA) 
            {
                nodeA = curr;
                break;
            }
            curr = (swapA < curr->info)? curr->left : curr->right;
        }

        curr = obj.root;
        while (curr != NULL) 
        {
            if (curr->info == swapB) 
            {
                nodeB = curr;
                break;
            }
            curr = (swapB < curr->info)? curr->left : curr->right;
        }

        nodeA->info = swapB;
        nodeB->info = swapA;

        cout<<"SWAP " << swapA << " " << swapB <<endl;
        cout<<"ISBST: "<< (obj.isBST() ? "YES" : "NO") <<endl;

        obj.search(swapA);
        obj.search(swapB);
        
        nodeA->info = swapA;
        nodeB->info = swapB;

        cout<<"SWAP " << swapA << " " << swapB <<endl;
        cout<<"ISBST: "<< (obj.isBST() ? "YES" : "NO") <<endl;
    }

    cout<<"SELECT " << i_val << ": "<< obj.select(i_val) <<endl;
    cout<<"RANK " << S1 << ": "<< obj.rank(S1) <<endl;
    cout<<"RANGE " << lo << " " << hi << ": "<< obj.countRange(lo, hi) <<endl;

    obj.deleteKey(D1, useSuccessor);
    cout<<"PREORDER: ";
    obj.pre_order(obj.root);
    cout<<endl;

    obj.deleteKey(D2, useSuccessor);
    cout << "PREORDER: ";
    obj.pre_order(obj.root);
    cout<<endl;

    obj.deleteKey(D3, useSuccessor);
    cout<<"PREORDER: ";
    obj.pre_order(obj.root);

    cout<<endl<<"ORDERS: " << obj.orders(obj.root) << endl;

    cout<<"SELECT " << j_val << ": "<< obj.select(j_val) <<endl;
    cout<< "RANK " << S1 << ": "<< obj.rank(S1) <<endl;
    cout<<"ISBST: "<<(obj.isBST() ? "YES" : "NO")<<endl;
    return 0;
}