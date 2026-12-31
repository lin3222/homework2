static bool checkMirror(TreeNode *left,TreeNode *right){
    if(left==NULL&&right==NULL){
        return true;
    }
    if(left==NULL||right==NULL){
        return false;
    }
    if(left->value !=right->value){
        return false;
    }
    return checkMirror(left->left,right->right)&&checkMirror(left->right,right->left);
}

bool is_symmetric(TreeNode *root) {
    if(root==NULL){
        return true;
    }
   return checkMirror(root->left,root->right);
     /* TODO 判断结构与符文值是否同时对称 */
}