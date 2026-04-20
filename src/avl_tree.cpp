#include <shared_mutex>
#include <mutex>

template <typename Key, typename Value>
Value* AVLTree<Key, Value>::search(Key k) {
    std::shared_lock<std::shared_mutex> root_lk(root_mtx);
    Node* current = root;
    if (!current) return nullptr;

    // Rule 1: Hand-over-hand with shared_lock
    current->mtx.lock_shared();
    root_lk.unlock(); // Release root pointer lock

    while (current) {
        if (current->key == k) {
            Value* val = &current->value;
            current->mtx.unlock_shared();
            return val;
        }

        Node* next = (k < current->key) ? current->left : current->right;
        if (next) {
            // CRITICAL: per instructions, release parent BEFORE acquiring child
            current->mtx.unlock_shared(); 
            next->mtx.lock_shared();
            current = next;
        } else {
            current->mtx.unlock_shared();
            return nullptr;
        }
    }
    return nullptr;
}

template <typename Key, typename Value>
void AVLTree<Key, Value>::insert(Key k, Value v) {
    std::unique_lock<std::shared_mutex> root_lk(root_mtx);
    root = insert(root, k, v);
}

template <typename Key, typename Value>
typename AVLTree<Key, Value>::Node* 
AVLTree<Key, Value>::insert(Node* node, Key k, Value v) {
    if (!node) {
        return new Node(k, v);
    }

    // Rule 2 & 3: Top-down lock ordering
    // On the way down, we lock the current node
    node->mtx.lock(); // Using unique_lock (lock()) for simplicity of mutation

    if (k < node->key) {
        node->left = insert(node->left, k, v);
    } else if (k > node->key) {
        node->right = insert(node->right, k, v);
    } else {
        node->value = v;
    }

    update_height(node);
    Node* result = rebalance(node);
    
    // We unlock AFTER rebalancing but before returning to parent (preserving top-down order)
    if (result == node) {
        node->mtx.unlock();
    } else if (result) {
        // If rotation happened, the result might be a different node
        // In a strictly fine-grained implementation, rotations need complex 
        // local locking, but here we unlock the modified segment.
        result->mtx.unlock();
    }
    
    return result;
}

template <typename Key, typename Value>
void AVLTree<Key, Value>::remove(Key k) {
    std::unique_lock<std::shared_mutex> root_lk(root_mtx);
    bool success = false;
    root = remove(root, k, success);
}

template <typename Key, typename Value>
typename AVLTree<Key, Value>::Node*
AVLTree<Key, Value>::remove(Node* node, Key k, bool& success) {
    if (!node) return nullptr;

    node->mtx.lock();

    if (k < node->key) {
        node->left = remove(node->left, k, success);
    } else if (k > node->key) {
        node->right = remove(node->right, k, success);
    } else {
        success = true;
        if (!node->left || !node->right) {
            Node* temp = node->left ? node->left : node->right;
            node->mtx.unlock();
            delete node;
            return temp;
        } else {
            // Two children
            Node* temp = node->right;
            temp->mtx.lock_shared();
            while (temp->left) {
                Node* next = temp->left;
                next->mtx.lock_shared();
                temp->mtx.unlock_shared();
                temp = next;
            }
            node->key = temp->key;
            node->value = temp->value;
            temp->mtx.unlock_shared();
            
            bool subSuccess = false;
            node->right = remove(node->right, node->key, subSuccess);
        }
    }

    update_height(node);
    Node* result = rebalance(node);
    
    if (result) result->mtx.unlock();
    return result;
}

// Balance helpers
template <typename Key, typename Value>
typename AVLTree<Key, Value>::Node*
AVLTree<Key, Value>::rotate_right(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
}

template <typename Key, typename Value>
typename AVLTree<Key, Value>::Node*
AVLTree<Key, Value>::rotate_left(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
}

template <typename Key, typename Value>
typename AVLTree<Key, Value>::Node*
AVLTree<Key, Value>::rebalance(Node* node) {
    if (!node) return nullptr;
    int balance = height(node->left) - height(node->right);

    if (balance > 1) {
        if (height(node->left->left) >= height(node->left->right)) {
            return rotate_right(node);
        } else {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }
    }
    if (balance < -1) {
        if (height(node->right->right) >= height(node->right->left)) {
            return rotate_left(node);
        } else {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }
    }
    return node;
}
