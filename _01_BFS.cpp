#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// Tree node
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};

void parallelBFS(Node* root)
{
    if (root == NULL) return;

    vector<Node*> frontier;
    frontier.push_back(root);

    cout << "BFS Traversal: ";

    while (!frontier.empty())
    {
        vector<Node*> next;

        #pragma omp parallel for
        for (int i = 0; i < frontier.size(); i++)
        {
            Node* node = frontier[i];

            #pragma omp critical
            cout << node->data << " ";

            // Left child
            if (node->left != NULL)
            {
                #pragma omp critical
                next.push_back(node->left);
            }

            // Right child
            if (node->right != NULL)
            {
                #pragma omp critical
                next.push_back(node->right);
            }
        }

        frontier = next;
    }

    cout << endl;
}

int main()
{
    /*
            Sample Tree:
                  1
                 / \
                2   3
               / \
              4   5
    */

    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    parallelBFS(root);

    return 0;
}
