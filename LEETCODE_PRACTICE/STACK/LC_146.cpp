// LEETCODE PROBLEM NUMBER 146  - LFU CACHE IMPLEMENTATION 


#include<bits/stdc++.h>
using namespace std;
class Node
{
public:
    int key;
    int val;
    Node* prev;
    Node* next;

    Node(int k, int v)
    {
        key = k;
        val = v;
        prev = nullptr;
        next = nullptr;
    }
};

class LRUCache {
public:
    unordered_map<int,Node*>mp;  //map to store the occurence 
    int capacity;
    Node* head;  //head pointer of the  doubly linked list 
    Node* tail;  // tail pointer of the doubly linked list

    void DeleteNode(Node* node)  //the function to delete the node from there current position
    {
        Node* prevNode=node->prev;
        Node* afterNode=node->next;
        prevNode->next=afterNode;
        afterNode->prev=prevNode;
    }
    void InsertAtHead(Node* node ) //function to add the node to the head of the Cache 
    {
        Node* afterHead=head->next;
        head->next=node;
        node->next=afterHead;
        node->prev=head;
        afterHead->prev=node;
    }
    LRUCache(int capacity_) {
        capacity=capacity_;
        head=new Node(-1,-1);
        tail=new Node(-1,-1);
        head->next=tail;
        tail->prev=head;
    }
    int get(int key) {
        if(mp.find(key)==mp.end())   //if the key is not present in the map
        {
            return -1;
        }
        else
        {
            Node* node = mp[key];
            DeleteNode(node);  //function to delete the node from the given position
            InsertAtHead(node);  //function to add the node to the head of the Cache
            return node->val;
        }
    }

    void put(int key, int value) {
        //if the key already exists in the map , we will update the value in the map then delete from the position and then add to the head of the node
        if(mp.find(key)!=mp.end())
        {   
            Node* node = mp[key];//pointing to the node which has the key-value as asked 
            node->val=value;//update the value of the key-value pair node 
            DeleteNode(node);  //function to delete the node from the given position
            InsertAtHead(node);  //function to add the node to the head of the Cache
        }
        else  //if the capacity of the Cache is already filled then we will
        {
            if(mp.size() == capacity) //if the size of the Cache is filled , we delete the least recently used data structure 
            {
                //the least recent used data is the one which is closest to the tail pointer
                Node* node = tail->prev;
                mp.erase(node->key);//deleting the node from the map as well
                DeleteNode(node); //deleting the node from that position
                delete node;
            }
            Node* node = new Node(key,value);//creating a new node with the value and the key given in the function while calling it 
            mp[key]=node;//inserting the new key-value pair in the map  
            InsertAtHead(node);//update the position of the node , by placing it in the head of the Cache by using the function 
        }
    }
};