template <typename T>
BST<T>::BST(int th) : root(nullptr), threshold(th) {}

template <typename T>
BST<T>::BST(const std::string input, int th) 
    : root(nullptr), threshold(th)
{ 
    buildFromInputString(input);
}

template <typename T>
BST<T>::BST(const BST& rhs) : root(nullptr){ 
    root = clone(rhs.root);
}

template <typename T>
BST<T>::BST(BST&& rhs) : root(rhs.root), threshold(rhs.threshold){
    rhs.root = nullptr;
}

template <typename T>
BST<T>::~BST() { 
    makeEmpty();
}

template <typename T>
void BST<T>::buildFromInputString(const std::string input) { 
    makeEmpty();
    std::istringstream iss(input);
    T value;
    while(iss >> value)
        insert(value);
}

template <typename T>
const BST<T>& BST<T>::operator=(const BST& rhs) { 
    if(this != &rhs) {
        BST tmp(rhs);
        std::swap(root, tmp.root);
        std::swap(threshold, tmp.threshold);
    }
    return *this;
}

template <typename T>
const BST<T>& BST<T>::operator=(BST&& rhs) {  
    if(this != &rhs){
        makeEmpty();
        root = rhs.root;
        threshold = rhs.threshold;
        rhs.root = nullptr;
    }
    return *this;
}

template <typename T>
bool BST<T>::empty() {
    return root == nullptr;
}

template <typename T>
void BST<T>::printInOrder() const { 
    printInOrder(root);
    std::cout << '\n';
}

template <typename T>
void BST<T>::printLevelOrder() const { 
    printLevelOrder(root);
}

template <typename T>
int BST<T>::numOfNodes() const { 
    return numOfNodes(root);
}

template <typename T>
int BST<T>::height() const { 
    return height(root);
}

template <typename T>
void BST<T>::makeEmpty() {
    makeEmpty(root);
}

template <typename T>
void BST<T>::insert(const T& v) { 
    insert(v, root);
}

template <typename T>
void BST<T>::insert(T&& v) { 
    insert(std::move(v), root);
}

template <typename T>
void BST<T>::remove(const T& v) {
    remove(v,root);
}

template <typename T>
bool BST<T>::contains(const T& v) {
    return contains(v,root,nullptr);
}

//private

template <typename T>
void BST<T>::printInOrder(BSTNode *t) const {
    if(!t) return;
    printInOrder(t->left);
    std::cout << t->element << ' ';
    printInOrder(t->right);
}

template <typename T>
void BST<T>::printLevelOrder(BSTNode *t) const {
    if(!t) return;
    std::queue<BSTNode*> q;
    q.push(t);
    while(!q.empty()) {
        BSTNode* cur = q.front(); q.pop();
        std::cout << cur->element << ' ';
        if(cur->left) q.push(cur->left);
        if(cur->right)  q.push(cur->right);
    }
    std::cout << '\n';
}

template <typename T>
void BST<T>::makeEmpty(BSTNode* &t) {
    if(t!=nullptr){
        makeEmpty(t->left);
        makeEmpty(t->right);
        delete t;
    }
    t = nullptr;
}

template <typename T>
void BST<T>::insert(const T& v, BSTNode*& t) {
    if (t == nullptr)
        t = new BSTNode(v, nullptr, nullptr, 0);  // move-construct and set count to 0
    else if (v < t->element)
        insert(std::move(v), t->left);   // keep moving v down the tree
    else if (t->element < v)
        insert(std::move(v), t->right);
    else
        ;  // duplicate: do nothing
}

template <typename T>
void BST<T>::insert(T&& v, BSTNode*& t) {
    if (t == nullptr)
        t = new BSTNode(std::move(v), nullptr, nullptr, 0);  // move-construct and set count to 0
    else if (v < t->element)
        insert(std::move(v), t->left);   // keep moving v down the tree
    else if (t->element < v)
        insert(std::move(v), t->right);
    else
        ;  // duplicate: do nothing
}


template <typename T>
void BST<T>::remove(const T& v, BSTNode *&t) {
    if(t == nullptr)
        return;
    if(v < t->element)
        remove(v,t->left);
    else if(t->element < v)
        remove(v,t->right);
    else if(t->left != nullptr && t->right != nullptr) {
        t->element = findMin(t->right)->element;
        remove(t->element, t->right);
    }
    else{
        BSTNode *oldNode = t;
        t = (t->left != nullptr) ? t->left : t->right;
        delete oldNode;
    }
}

template <typename T>
bool BST<T>::contains(const T& v, BSTNode*& t, BSTNode** parentLink) {
    if (t == nullptr)
        return false;

    if (v < t->element)
        return contains(v, t->left, &t);
    else if (t->element < v)
        return contains(v, t->right, &t);
    else {
        // Found it
        t->search_count++;

        // If count hasn’t reached threshold yet
        if (t->search_count < threshold)
            return true;

        // If node is root, reset and stop
        if (parentLink == nullptr) {
            t->search_count = 0;
            return true;
        }

        BSTNode* parent = *parentLink;

        // Rotate up one level
        if (parent->left == t) {
            // Right rotation around parent
            rotateWithLeftChild(*parentLink);
            (*parentLink)->search_count = 0;  // reset the moved-up node
        }
        else if (parent->right == t) {
            // Left rotation around parent
            rotateWithRightChild(*parentLink);
            (*parentLink)->search_count = 0;
        }

        return true;
    }
}

template <typename T>
int BST<T>::numOfNodes(BSTNode *t) const {
    if(t == nullptr)
        return 0;
    else
        return 1 + numOfNodes(t->left) + numOfNodes(t->right);
}

template <typename T>
int BST<T>::height(BSTNode *t) const {
    if (t == nullptr)
        return -1;
    else {
        int leftHeight  = height(t->left);
        int rightHeight = height(t->right);
        return 1 + std::max(leftHeight, rightHeight);
    }
}

template <typename T>
typename BST<T>::BSTNode* 
BST<T>::clone(BSTNode *t) const {
    if(t == nullptr)
        return nullptr;
    else
        return new BSTNode{t->element, clone(t->left), clone(t->right), t->search_count};
}

template <typename T>
typename BST<T>::BSTNode*
BST<T>::findMin(BSTNode *t) const {
    if(t == nullptr)
        return nullptr;
    if(t->left == nullptr)
        return t;
    return findMin(t->left);
}

// Right rotation: child is LEFT of parent (lift left child)
template <typename T>
void BST<T>::rotateWithLeftChild(BSTNode*& parentRef) {
    BSTNode* p = parentRef;
    if (!p || !p->left) return;
    BSTNode* t = p->left;

    p->left   = t->right;
    t->right  = p;
    parentRef = t;                      
}

// Left rotation: child is RIGHT of parent (lift right child)
template <typename T>
void BST<T>::rotateWithRightChild(BSTNode*& parentRef) {
    BSTNode* p = parentRef;
    if (!p || !p->right) return;         
    BSTNode* t = p->right;               

    p->right  = t->left;                 
    t->left   = p;                       
    parentRef = t;                       
}