#include <iostream>
// #include <regex>
using namespace std;
struct Node {
  int data;
  Node *myhead;
  Node *next;
};
Node *head;
Node *tail;
int listsize;
void headinsret(int x, Node *&head, Node *&tail) {
  Node *node = new Node;
  node->data = x;
  if (listsize == 0) {
    node->myhead = nullptr;
    node->next = nullptr;
    tail = head = node;
  } else {
    Node *p = head;
    p->myhead = node;
    node->next = p;
    node->myhead = nullptr;
    head = node;
  }
  listsize++;
  return;
}
Node *find(int x, Node *&head) {
  Node *p = head;
  while (p) {
    if (p->data == x)
      return p;
    p = p->next;
  }
  return nullptr;
}
void kill(int x, Node *&head, Node *&tail) {
  Node *p = find(x, head);
  if(!p)return;
  bool kil = 0;
  if (p == head && p == tail) {
  head = tail = nullptr;
  delete p;
  listsize--;
  return;
}

  else if (p == head) {
    head = p->next;
    p->next->myhead = nullptr;
    p->next = nullptr;
    delete (p);
    kil = 1;
  }
else  if (p == tail) 
    tail = p->myhead;
    p->myhead->next = nullptr;
    p->myhead = nullptr;
    delete p;
    kil = 1;
  }
  if (!kil) {
    p->myhead->next = p->next;
    p->next->myhead = p->myhead;
    p->next = p->myhead = nullptr;
    delete p;
  }
  listsize--;
  return;
}
void tailinsert(int x, Node *&head, Node *&tail) {
  bool i=0;
  if (listsize == 0){    headinsret(x, head, tail);
                         i=1;
                    }
  else {
    Node *node = new Node;
    node->myhead = tail;
    tail->next = node;
    node->data = x;
    node->next = nullptr;
    tail = node;
  }
  if(!i)
  listsize++;
  return;
}
void insert(int x, int y, Node *&head, Node *&tail) {
  bool ok=1;
  Node *p = find(x, head);
  if (p == head){    headinsret(y, head, tail);
                     ok=0;
                }
  else if (p == tail){
    tailinsert(y, head, tail);
    ok=0;
  }
  else {
    Node *node = new Node;
    node->data = y;
    node->myhead = p;
    node->next = p->next;
    if(p->next)
      p->next->myhead=node;
    p->next = node;
    
  }
  if(ok)
  listsize++;
  return;
}
int main() {
  int n, m; // n,节点数，m,操作数
  cin >> n >> m;
  while (n--) {
    int x;
    cin >> x;
    headinsret(x, head, tail);
  }
  while (m--) {
    int x; // 1为头插，2尾，3删除，4中间插入
    cin>>x;
    if (x == 1) {
      int y;
      cin >> y;
      headinsret(y, head, tail);
    }
    if (x == 2) {
      int y;
      cin >> y;
      tailinsert(y, head, tail);
    }
    if (x == 3) {
      int y;
      cin >> y;
      kill(y, head, tail);
    }
    if (x == 4) {
      int y, z;
      cin >> y >> z;
      insert(y, z, head, tail);
    }
  }
  Node *p = head;
  while (p) {
    cout << p->data << " ";
    p = p->next;
  }
}
