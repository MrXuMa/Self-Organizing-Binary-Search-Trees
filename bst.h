/*Tyler Fink COP4530 Dr. Duan*/
#include <string>
#include <sstream>
#include <queue>

namespace cop4530{

template <typename T>
class BST{
    public:
        BST(int th=1);                                          //constructor
        BST(const std::string input, int th=1);                 //constructor w/ values
        BST(const BST&);                                        //copy
        BST(BST&&);                                             //move
        ~BST();                                                 //destructor
        void buildFromInputString(const std::string input);     //build tree based off input string
        const BST & operator=(const BST&);
        const BST & operator=(BST&&);
        bool empty();

        void printInOrder() const;
        void printLevelOrder() const;
        int numOfNodes() const;
        int height() const;
        void makeEmpty();
        void insert(const T& v);
        void insert(T &&v);
        void remove(const T& v);
        bool contains(const T& v);

    private:
        struct BSTNode {
            T element;
            BSTNode *left;
            BSTNode *right;
            int search_count;

            BSTNode(const T &theElement, BSTNode *lt, BSTNode *rt, const int &theCount) 
                : element(theElement), left(lt), right(rt), search_count(theCount) {}
            BSTNode(T &&theElement, BSTNode *lt, BSTNode *rt, const int &theCount)
                : element(std::move(theElement)), left(lt), right(rt), search_count(theCount) {}
        };

        BSTNode* root;
        int threshold;

        void printInOrder(BSTNode *t) const;
        void printLevelOrder(BSTNode *t) const;
        void makeEmpty(BSTNode* &t);
        void insert(const T& v, BSTNode *&t);
        void insert(T&& v, BSTNode *&t);
        void remove(const T& v, BSTNode *&t); 
        bool contains(const T& v, BSTNode *&t, BSTNode** parentLink); //might need more parameters
        int numOfNodes(BSTNode *t) const;
        int height(BSTNode *t) const;
        BSTNode *clone(BSTNode *t) const;
        BSTNode *findMin(BSTNode *t) const;
        void rotateWithLeftChild(BSTNode*& parentRef);
        void rotateWithRightChild(BSTNode*& parentRef);
};

#include "bst.hpp"

}