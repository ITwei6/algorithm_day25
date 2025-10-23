//相同的子问题：给我三个柱子，以及A柱子上盘子的数量，让我把A柱子上的一堆盘子(n-1)借助B柱子转移到C柱子上
void dfs(vector<int>& A, vector<int>& B, vector<int>& C, int n)
{
    //出口条件：当n==1时，子问题就不一样了，直接将A柱子上的盘子转移到C柱子上去
    if (n == 1)
    {
        C.push_back(A.back());
        A.pop_back();
        return;
    }
    //1.将A柱子上的n-1个盘子借助C柱子转移到B柱子上去
    dfs(A, C, B, n - 1);
    //2.然后将A柱子最底下面的盘子转移到C上去
    C.push_back(A.back());
    A.pop_back();
    //3.将B柱子上的n-1个盘子借助A柱子转移到C柱子上去
    dfs(B, A, C, n - 1);
}
void hanota(vector<int>& A, vector<int>& B, vector<int>& C)
{
    int n = A.size();
    dfs(A, B, C, n);
}
//赋予这个函数一个任务，给你两个链表，你一定可以将这两个链表合并成功并且返回合并后的链表头结点
ListNode* dfs(ListNode* list1, ListNode* list2)
{
    if (list1 == nullptr)return list2;
    if (list2 == nullptr)return list1;
    //首先要找到两个链表中的较小头结点，然后将剩下的两个链表合并
    if (list1->val < list2->val)
    {
        //将剩下的两个链表合并一定可以合并成功返回合并后的头结点W
        list1->next = dfs(list1->next, list2);
        return list1;
    }
    else
    {
        list2->next = dfs(list2->next, list1);
        return list2;
    }
}
ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
{
    return dfs(list1, list2);
}
//赋予这个函数一个任务，给你一个链表头节点，可以让该链表逆转，并且返回新的头结】点
ListNode* reverseList(ListNode* head)
{
    if (head == nullptr)return nullptr;
    //当前结点为叶子结点时就是新的头结点
    if (head->next == nullptr)return head;
    ListNode* newhead = reverseList(head->next);//将当前结点的后面链表逆转，并返回新的头结点
    //然后将当前结点放在逆转结点的后面，
    head->next->next = head;
    head->next = nullptr;
    //返回逆转后的新结点
    return newhead;
}
//赋予该函数一个任务：给你一个链表的根节点，让你实现该链表两两交换，并返回交换完毕后的新头结点
ListNode* swapPairs(ListNode* head)
{
    if (head == nullptr || head->next == nullptr)return head;
    //先将链表的后面开始两两交换(第二对)
    ListNode* newhead = swapPairs(head->next->next);//一定可以完成任务,完成链表两两交换，并且返回新的头结点
    //后面链表交换完毕后，就可以让前面的两个结点两两交换，然后与后面的交换的链表连在一起即可
    head->next->next = head;
    //要记录一下第二个结点，是作为新结点的
    ListNode* next = head->next;
    head->next = newhead;
    //返回两两交换后的新的头结点,应该是第二个结点
    return next;
}
double myPow(double x, long long n)
{
    if (n == 0)return 1;
    //首先要判断一下n是正数还是负数,如果是负数需要转换为正数,不过也可以最后处理,先直接绝对值
    //要求x^n，你先给我求出x^(n/2)出来
    double ret = myPow(x, abs(n / 2));
    //再根据n是奇数还是偶数来决定是否再填一个数
    ret = n % 2 == 0 ? ret * ret : ret * ret * x;
    //最后再判断n是负数还是正数
    return n < 0 ? 1 / ret : ret;
}
//赋予这个函数一个任务：给你一个结点，你就能将该结点的值计算出来，并将结果返回
bool evaluateTree(TreeNode* root)
{
    //当遇到叶子结点时，就可以直接返回了，因为不需要计算就找到结果了
    if (root->left == nullptr && root->right == nullptr)
        return root->val == 0 ? false : true;
    //想计算根结点的值，首先得计算出左子树的结果
    bool b1 = evaluateTree(root->left);
    //再计算出右子树的结果
    bool b2 = evaluateTree(root->right);
    //最后再与根进行计算就可以计算出结果
    return root->val == 2 ? b1 || b2 : b1 && b2;
}
int dfs(TreeNode* root, int presum)
{
    if (root == nullptr)return 0;
    //首先将当前值与上面路径之和计算和
    int cursum = presum * 10 + root->val;
    //如果是叶子结点就直接返回叶子结点值，就不用计算了
    if (root->left == nullptr && root->right == nullptr)return cursum;
    //然后计算左子树的路径和
    int left = dfs(root->left, cursum);
    //计算右子树的路径和
    int right = dfs(root->right, cursum);
    //然后将左右子树的路径和相加
    return left + right;
}
int sumNumbers(TreeNode* root)
{
    int presum = 0;
    return dfs(root, presum);
}
