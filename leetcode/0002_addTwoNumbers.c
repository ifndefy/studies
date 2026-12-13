/*
2. Add Two Numbers
Solved
Medium
Topics
premium lock icon
Companies
You are given two non-empty linked lists representing two non-negative integers. The digits are stored in reverse order, and each of their nodes contains a single digit. Add the two numbers and return the sum as a linked list.

You may assume the two numbers do not contain any leading zero, except the number 0 itself.

 

Example 1:


Input: l1 = [2,4,3], l2 = [5,6,4]
Output: [7,0,8]
Explanation: 342 + 465 = 807.
Example 2:

Input: l1 = [0], l2 = [0]
Output: [0]
Example 3:

Input: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
Output: [8,9,9,9,0,0,0,1]
 

Constraints:

The number of nodes in each linked list is in the range [1, 100].
0 <= Node.val <= 9
It is guaranteed that the list represents a number that does not have leading zeros.
*/

#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

typedef struct ListNode ListNode;

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    ListNode* curr = l2;
    int c = 0;
    int x = 0;

    while (l1 != NULL) {
        x = curr->val + l1->val + c;
        c = x / 10;
        curr->val = x % 10;

        if (curr->next == NULL) {
            curr->next = l1->next;
            break;
        }

        if (l1->next == NULL) {
            break;
        }

        l1 = l1->next;
        curr = curr->next;
    }
    while (curr->next != NULL) {
        if (c == 0) {
            return l2;
        }
        curr = curr->next;
        x = curr->val + c;
        c = x / 10;
        curr->val = x % 10;
    }

    if (c == 0) {
        return l2;
    }

    curr->next = malloc(sizeof(ListNode));
    curr = curr->next;
    curr->next = NULL;
    curr->val = c;
}