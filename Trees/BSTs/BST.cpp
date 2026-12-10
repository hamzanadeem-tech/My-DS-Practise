#include <iostream>
using namespace std;

class Node
{
public:
    int Data;
    Node *Left;
    Node *Right;
    Node()
    {
        Data = 0;
        Left = Right = nullptr;
    }
};
class BST
{
public:
    Node *Root;
    BST()
    {
        Root = nullptr;
    }
    void Insert(int d)
    {
        Node *Temp = new Node();
        Temp->Data = d;
        if (Root == nullptr)
        {
            Root = Temp;
            return;
        }
        Node *Curr = Root;
        Node *Parent = nullptr;
        while (Curr != nullptr)
        {
            Parent = Curr;
            if (d > Curr->Data)
            {
                Curr = Curr->Right;
            }
            else
                Curr = Curr->Left;
        }
        if (d > Parent->Data)
        {
            Parent->Right = Temp;
        }
        else
            Parent->Left = Temp;
    }
    void InOrder(Node *Temp)
    {
        if (Temp == nullptr) // Base Case
        {
            return;
        }
        InOrder(Temp->Left);
        cout << Temp->Data << "\t";
        InOrder(Temp->Right);
    }
    void PreOrder(Node *Temp)
    {
        if (Temp == nullptr) // Base Case
        {
            return;
        }
        cout << Temp->Data << "\t";
        PreOrder(Temp->Left);
        PreOrder(Temp->Right);
    }
    void PostOrder(Node *Temp)
    {
        if (Temp == nullptr) // Base Case
        {
            return;
        }
        PostOrder(Temp->Left);
        PostOrder(Temp->Right);
        cout << Temp->Data << "\t";
    }
    void Delete(int d)
    {
        if (Root == nullptr)
        {
            cout << "Nothing to delete";
            return;
        }
        Node *Curr = Root;
        Node *Parent = nullptr;
        while (Curr != nullptr && Curr->Data != d)
        {
            if (Curr->Data == d)
            {
                break;
            }
            Parent = Curr;
            if (d > Curr->Data)
            {
                Curr = Curr->Right;
            }
            else
                Curr = Curr->Left;
        }
        if (Curr == nullptr)
        {
            cout << "Data not found to delete";
            return;
        }
        else if (Curr->Left == nullptr && Curr->Right == nullptr)
        {
            if (Curr == Root)
            {
                Root = nullptr;
            }
            else if (Curr == Parent->Left)
            {
                Parent->Left = nullptr;
            }
            else
                Parent->Right = nullptr;
            delete Curr;
        }

        else if (Curr->Left == nullptr)
        {
            if (Root == Curr)
            {
                Root = Root->Right;
            }
            else if (Curr == Parent->Left)
            {
                Parent->Left = Curr->Right;
            }
            else
                Parent->Right = Curr->Right;
            delete Curr;
        }
        else if (Curr->Right == nullptr)
        {
            if (Root == Curr)
            {
                Root = Root->Left;
            }
            else if (Curr == Parent->Left)
            {
                Parent->Left = Curr->Left;
            }
            else
                Parent->Right = Curr->Left;
        }

        // INORDER SUCCESSOR
        else
        {
            Node *SP = Curr;
            Node *Successor = SP->Right;
            while (Successor->Left != nullptr)
            {
                SP = Successor;
                Successor = Successor->Left;
            }
            Curr->Data = Successor->Data;
            if (SP->Left == Successor)
            {
                SP->Left = Successor->Right;
            }
            else
            {
                SP->Right = Successor->Right;
            }
            delete Successor;
        }
        // INORDER PREDECCESSOR
        // else
        // {
        //     Node *PP = Curr; // Predecessor Parent
        //     Node *Predecessor = PP->Left;
            
        //     // Find the largest node in the left subtree
        //     while (Predecessor->Right != nullptr)
        //     {
        //         PP = Predecessor;
        //         Predecessor = Predecessor->Right;
        //     }
            
        //     // Copy predecessor's data to the current node
        //     Curr->Data = Predecessor->Data;
            
        //     // Re-link the predecessor's left child (if any) to its parent
        //     if (PP->Right == Predecessor)
        //     {
        //         PP->Right = Predecessor->Left;
        //     }
        //     else
        //     {
        //         // Executes if Predecessor was the immediate left child of Curr
        //         PP->Left = Predecessor->Left;
        //     }
            
        //     delete Predecessor;
        // }
    }
    int FindMin()
    {
        if (Root == nullptr)
        {
            cout << "Tree is empty" << endl;
            return -1;
        }
        Node *Curr = Root;
        while (Curr->Left != nullptr)
        {
            Curr = Curr->Left;
        }
        return Curr->Data;
    }

    int FindMax()
    {
        if (Root == nullptr)
        {
            cout << "Tree is empty" << endl;
            return -1;
        }
        Node *Curr = Root;
        while (Curr->Right != nullptr)
        {
            Curr = Curr->Right;
        }
        return Curr->Data;
    }

    bool Search(int d)
    {
        Node *Curr = Root;
        while (Curr != nullptr)
        {
            if (Curr->Data == d)
            {
                return true;
            }
            else if (d > Curr->Data)
            {
                Curr = Curr->Right;
            }
            else
            {
                Curr = Curr->Left;
            }
        }
        return false;
    }
};

int main()
{
    BST tree;
    tree.Insert(50);
    tree.Insert(25);
    tree.Insert(15);
    tree.Insert(7);
    tree.Insert(20);
    tree.Insert(80);
    tree.Insert(90);
    tree.Insert(85);
    tree.Insert(100);
    cout << "Minimum: " << tree.FindMin() << endl;
    cout << "Maximum: " << tree.FindMax() << endl;

    if (tree.Search(85))
    {
        cout << "85 found in BST" << endl;
    }
    else
    {
        cout << "85 not found in BST" << endl;
    }
    tree.PreOrder(tree.Root);
    cout << endl;
    tree.Delete(90);
    tree.PreOrder(tree.Root);
    cout << endl;
    tree.Delete(100);
    tree.PreOrder(tree.Root);
    cout << endl;
    tree.Delete(20);
    tree.PreOrder(tree.Root);
    cout << endl;
    tree.Delete(50);
    tree.PreOrder(tree.Root);
    return 0;
}