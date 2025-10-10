#include "avl_map.hpp"

//Constructor
template<typename Key, typename Value>
avl_map<Key, Value>::avl_map() : root(nullptr), node_count(0){}

// Destructor
template<typename Key, typename Value>
avl_map<Key, Value>::~avl_map(){
    destroy(root);
}

// Accessor to the private parse function: Parse key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::parse(ifstream& file, avl_map<Key, Value> avl_map, map<Key, Value> map, list<Key> zipList){
    // Accessing the private insert function
    root = parseMap(file, avl_map, map, zipList);
}

// Accessor to the private insert function: Inserts key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::insert(const Key& key, const Value& value){
    // Accessing the private insert function
    root = insertMap(root, key, value);
}

// Accessor to the private insert function: Removes key-value pair 
template<typename Key, typename Value>
void avl_map<Key, Value>::erase(const Key& key){
    // Accessing the private erase function
    root = eraseMap(root, key);
}

// Accessor to the private insert function: Returns an iterator
template<typename Key, typename Value>
typename avl_map<Key, Value>::iterator find(const Key& key){
    // Accessing the private find function
    root = findMap(root, key);
} 

template<typename Key, typename Value>
typename avl_map<Key,Value>::iterator begin(){

}

template<typename Key, typename Value>
typename avl_map<Key,Value>::iterator end(){

}

// Private functions
// This function will insert the new information into their corresponding spot recursively and balance the tree if needed
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key, Value>::insertMap(avl_node<Key,Value>* node, const Key& key, const Value& value){
    // If current node is empty, we will return and insert the new informations there
    if(node == nullptr){
        return new avl_node<Key, Value>(key, value);
    }   

    // Checking if where the node goes to the right or left
    if(key < node->key){ // if the key is less than current node key, we will recursive with left node
        node->mpLeft = insertMap(node->left, key, value);

    }else if(key > node->key){ // if the key is greater than current knode ey, we will recursive with right node
        node->mpRight = insertMap(node->right, key, value);

    }else{ // if there is a duplicate return the current node and randomly select a different ZIP code
        node->value = value;
        return node;
    }

    // Increase height
    node->height = 1 + max(height(node->left), height(node->right));
    
    // Get the valance value. 1 = left subtree is taller, -1 = right subtree is taller
    int balance = getBalance(node);

    // Rebalance the tree if needed
    if(balance == 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(key < node->key){ // This will be left-left situation
            return rightRotate(node);

        }else if(key > node->key){ // This will be left-right situation
            node->mpLeft = leftRotate(node->mpLeft);
            return rightRotate(node);

        }
    }else if(balance == -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(key < node->key){ // This will be right-left situation
            node->mpRight = rightRotate(node->mpRight);
            return leftRotate(node);

        }else if(key > node->key){ // This will be right-right situation
            return leftRotate(node);
        }
    }
    return node;
}

// delete the key-value pair inserted and balance the tree after 
template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::eraseMap(avl_node<Key,Value>* node, const Key& key){
    // If the node is empty, it will return nullptr
    if(node == nullptr){
        return nullptr;
    }
    // Find the node with the same key
    node = find(node, key);

    // If the node user wants to erase doesn't exist foundNode will be nullptr
    // In this case, we will return nullptr
    if(node == nullptr){
        return nullptr;
    }else{ // If the node is found we will erase the node
        // Check if there is a childnode to this found node
        if(node->mpRight != nullptr || node->mpLeft){
            avl_node* tempLeft = node->mpLeft;
            avl_node* tempRight = node->mpRight;
            if(tempLeft == nullptr){//If the left node is empty, it will make current node to the right node
                // delete the current node
                node(delete);
                node == tempRight;
            }else{ // otherwise, we will make the current node to the left node
                //delete the current node
                node(delete);
                node == tempLeft;
            } 

        }else{// If there are no childnode
            avl_node* erasingNode = node;
            //delete the found node
            delete(node);
            //In this case we don't need to balance the tree so return the erased node
            return erasingNode;
        }
    }
    updateHeight(node);
    // get the balance
    int balance = getBalance(node);

    //we will balance the tree if needed
    // Check if the right or left is taller
    if(balance > 1){ // This means the left tree is taller
        // We will check if it's a left-right or left-left situation
        if(getbalance(node->left) >= 0){ // This will be left-left situation
            return rightRotate(node);

        }else if(getbalance(node->left) < 0){ // This will be left-right situation
            node->mpLeft = leftRotate(node->mpLeft);
            return rightRotate(node);

        }
    }else if(balance < -1){ // This means the right tree is taller
        // We will check if it's a right-right or right-left situation
        if(getbalance(node->left) <= 0){ // This will be right-left situation
            node->mpRight = rightRotate(node->mpRight);
            return leftRotate(node);

        }else if(getbalance(node->left) > 0){ // This will be right-right situation
            return leftRotate(node);
        }
    }
    return node;
}

template<typename Key, typename Value>
avl_node<Key,Value>* avl_map<Key,Value>::findMap(avl_node<Key, Value>* node, const Key& key){
    // If the node is empty, meaning couldn't find the node
    if(node == nullptr){
        // return nullptr indicating we couldn't find the node
        return nullptr;
    }

    // If node isn't found keep looking for the specific node recursively
    if(key < node->key){
        findMap(node->mpLeft, key);

    }else if(key > node-> key){
        findMap(node->mpRight, key);

    }else(key == node->key){ // If found, return the node
        return node;
    }    
}

// THis is used to do the left rotation
template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::leftRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the left node
    // And re-organize the nodes so it can do the left rotation
    avl_node* currentNode = node->mpleft;
    node->mpLeft = currentNode->mpRight;
    currentNode->right = node;

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);

    // return the organized node
    return node;
}

template<typename Key, typename Value>
avl_node<Key, Value>* avl_map<Key,Value>::rightRotate(avl_node<Key, Value>* node){
    // Create a new node where it holds the right node
    // And re-organize the nodes so it can do the left rotation
    avl_node* currentNode = node->mpRight;
    node->mpRight = currentNode->mpLeft;
    currentNode->left = node;

    // Update the height for both node
    updateHeight(node);
    updateHeight(currentNode);

    // return the organized node
    return node;
}

// return the height of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getHeight(avl_node<Key, Value>* node){
    return node->height;
}

// return the balance of current node so we can get the information
template<typename Key, typename Value>
int avl_map<Key,Value>::getBalance(avl_node<Key, Value>* node){
    return balance;
}

// Updating the current node height.
template<typename Key, typename Value>
void updateHeight(avl_node<Key, Value>* node){
    // The height is found by max of right and left + 1 so making two int variable to find each height
    int rightHeight = getHeight(node->mpRight);
    int leftHeight = getHeight(node->mpLeft);
    int currentHeight = max(rightHeight, leftHeight) + 1;

    // Return the updated height
    return currentHeight;
}

// This will delete all nodes that is lower than the current node in the tree
template<typename Key, typename Value>
void destroy(avl_node<Key, Value>* node){
    // if node is empty, meaning it reached the leafnode, it will end the recursive
    if(node == nullptr){
        return;
    }

    // it will recursive until it reaches the end
    destroy(node->mpLeft);
    destroy(node->mpRight);

    // When it reches the end, the leadnode, it will start delete it's node
    delete(node);
}