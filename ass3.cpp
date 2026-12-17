
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const string STUDENT = "Abdul Rehman Awan";
const string ROLL = "F24-0651";
const int RR = 51, T = 5, U = 1;
const int N = 8 + (RR % 5);

struct Record {
    string id, name, service;
    int priority;
};

void banner() {
    time_t now = time(0);
    tm *lt = localtime(&now);
    cout << "\n========================================================\n"
         << "             DATA STRUCTURES AND ALGORITHMS\n"
         << "                    ASSIGNMENT 3\n"
         << "Student Name : " << STUDENT << "\n"
         << "Roll Number  : " << ROLL << "\n"
         << "Date         : " << put_time(lt, "%d-%m-%Y") << "\n"
         << "Time         : " << put_time(lt, "%H:%M:%S") << "\n"
         << "========================================================\n";
}

Record makeRecord(int k) {
    Record r;
    r.id = string("51") + (k < 10 ? "0" : "") + to_string(k);
    const string names[N] = {"Abdul Rehman Awan","Ali Hassan","Usman Tariq",
        "Hammad Khan","Bilal Ahmed","Saad Malik","Hamza Iqbal",
        "Zain Abbas","Danish Raza"};
    const string services[N] = {"Cash withdrawal","Cash deposit","Bill payment",
        "Account inquiry","Cheque deposit","Funds transfer","New account help",
        "ATM card issue","Statement request"};
    r.name = names[k-1];
    r.service = services[k-1];
    r.priority = ((k * (U + 2) + T) % 3) + 1;
    return r;
}

void show(const Record &r) {
    cout << "[" << r.id << "] " << r.name << " | " << r.service
         << " | Priority " << r.priority << "\n";
}

// Part 1: Queue using singly linked list
struct QNode {
    Record data;
    QNode *next;
    QNode(Record r):data(r),next(NULL){}
};

class LinkedQueue {
    QNode *frontPtr, *rearPtr;
    int count;
public:
    LinkedQueue():frontPtr(NULL),rearPtr(NULL),count(0){}
    ~LinkedQueue(){ while(!isEmpty()) dequeue(); }

    bool isEmpty(){ return frontPtr==NULL; }

    void enqueue(Record r){
        QNode *n=new QNode(r);
        if(rearPtr) rearPtr->next=n;
        else frontPtr=n;
        rearPtr=n;
        count++;
    }

    bool dequeue(Record *removed=NULL){
        if(isEmpty()) return false;
        QNode *p=frontPtr;
        if(removed) *removed=p->data;
        frontPtr=frontPtr->next;
        if(!frontPtr) rearPtr=NULL;
        delete p;
        count--;
        return true;
    }

    void front(){
        if(isEmpty()) cout<<"Queue is empty.\n";
        else {cout<<"Front: ";show(frontPtr->data);}
    }

    void display(){
        if(isEmpty()){cout<<"Queue is empty.\n";return;}
        for(QNode *p=frontPtr;p;p=p->next) show(p->data);
        cout<<"Queue size: "<<count<<"\n";
    }

    void status(){
        cout<<"Size: "<<count<<"\n";
        if(isEmpty()) cout<<"Front: none | Rear: none\n";
        else {
            cout<<"Front: "<<frontPtr->data.id
                <<" | Rear: "<<rearPtr->data.id<<"\n";
        }
    }
};

// Part 2: Priority queue using sorted linked list
struct PNode {
    Record data;
    PNode *next;
    PNode(Record r):data(r),next(NULL){}
};

class PriorityList {
    PNode *head;
public:
    PriorityList():head(NULL){}
    ~PriorityList(){
        while(head){
            PNode*p=head;
            head=head->next;
            delete p;
        }
    }

    void insert(Record r){
        PNode*n=new PNode(r);
        if(!head || r.priority<head->data.priority){
            n->next=head;
            head=n;
            return;
        }
        PNode*p=head;
        while(p->next && p->next->data.priority<=r.priority)
            p=p->next;
        n->next=p->next;
        p->next=n;
    }

    bool remove(Record &r){
        if(!head)return false;
        PNode*p=head;
        r=p->data;
        head=head->next;
        delete p;
        return true;
    }

    void display(){
        if(!head){cout<<"Priority queue empty.\n";return;}
        for(PNode*p=head;p;p=p->next)show(p->data);
    }
};

// Part 3: Deque using doubly linked list
struct DNode {
    Record data;
    DNode *prev,*next;
    DNode(Record r):data(r),prev(NULL),next(NULL){}
};

class DequeList {
    DNode *first,*last;
public:
    DequeList():first(NULL),last(NULL){}
    ~DequeList(){
        Record r;
        while(deleteFront(r)){}
    }

    void insertFront(Record r){
        DNode*n=new DNode(r);
        if(!first)first=last=n;
        else{
            n->next=first;
            first->prev=n;
            first=n;
        }
    }

    void insertRear(Record r){
        DNode*n=new DNode(r);
        if(!last)first=last=n;
        else{
            last->next=n;
            n->prev=last;
            last=n;
        }
    }

    bool deleteFront(Record&r){
        if(!first)return false;
        DNode*p=first;
        r=p->data;
        first=first->next;
        if(first)first->prev=NULL;
        else last=NULL;
        delete p;
        return true;
    }

    bool deleteRear(Record&r){
        if(!last)return false;
        DNode*p=last;
        r=p->data;
        last=last->prev;
        if(last)last->next=NULL;
        else first=NULL;
        delete p;
        return true;
    }

    void display(){
        if(!first){cout<<"Deque empty.\n";return;}
        for(DNode*p=first;p;p=p->next)show(p->data);
    }
};

// Part 4: Searching and sorting
int linearSearch(Record a[],int n,string id,int &comparisons){
    comparisons=0;
    for(int i=0;i<n;i++){
        comparisons++;
        if(a[i].id==id)return i;
    }
    return -1;
}

void sortByID(Record a[],int n){
    for(int i=1;i<n;i++){
        Record key=a[i];
        int j=i-1;
        while(j>=0 && a[j].id>key.id){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=key;
    }
}

int binarySearch(Record a[],int n,string id,int &comparisons){
    int low=0,high=n-1;
    comparisons=0;

    while(low<=high){
        int mid=(low+high)/2;
        comparisons++;

        cout<<"low="<<low<<", mid="<<mid
            <<", high="<<high<<" -> "<<a[mid].id<<"\n";

        if(a[mid].id==id)return mid;
        if(a[mid].id<id)low=mid+1;
        else high=mid-1;
    }
    return -1;
}

int main(){
    banner();

    cout<<"Personalized values: RR=51, T=5, U=1, N=8+(51 mod 5)="
        <<N<<"\n";

    Record records[N];
    for(int i=1;i<=N;i++)
        records[i-1]=makeRecord(i);

    cout<<"\nASSIGNED SYSTEM: BANK COUNTER SERVICE SYSTEM\n";
    cout<<"Generated records:\n";
    for(int i=0;i<N;i++)show(records[i]);

    cout<<"\n--- PART 1: LINKED-LIST QUEUE ---\n";
    LinkedQueue q;
    for(int i=0;i<N;i++)q.enqueue(records[i]);

    cout<<"Initial FIFO queue:\n";
    q.display();

    for(int i=0;i<3;i++){
        Record r;
        if(q.dequeue(&r)){
            cout<<"Dequeued: ";
            show(r);
            q.front();
            q.status();
        }
    }

    cout<<"Remaining queue:\n";
    q.display();

    while(q.dequeue()){}
    cout<<"After removing remaining records: ";
    q.status();

    cout<<"Attempt dequeue on empty queue: "
        <<(q.dequeue()?"success":"not possible - queue empty")<<"\n";

    cout<<"\n--- PART 2: PRIORITY QUEUE ---\n";
    PriorityList pq;

    for(int i=0;i<N;i++){
        pq.insert(records[i]);
        cout<<"After inserting "<<records[i].id<<":\n";
        pq.display();
    }

    cout<<"Serving order:\n";
    Record served;
    while(pq.remove(served))show(served);

    cout<<"Equal priorities retain arrival order.\n";

    cout<<"\n--- PART 3: DEQUE ---\n";
    DequeList dq;

    for(int i=0;i<N;i++)dq.insertRear(records[i]);

    cout<<"After inserting original records:\n";
    dq.display();

    Record vip={"5199",STUDENT,"VIP customer service",1};
    dq.insertFront(vip);

    cout<<"After VIP inserted at front:\n";
    dq.display();

    Record removed;
    dq.deleteRear(removed);
    cout<<"Deleted from rear: ";
    show(removed);

    cout<<"Deque now:\n";
    dq.display();

    dq.insertRear(records[N-1]);
    dq.deleteFront(removed);

    cout<<"Deleted from front: ";
    show(removed);

    cout<<"Final deque:\n";
    dq.display();

    cout<<"\n--- PART 4A: LINEAR SEARCH ---\n";
    string existing="5107",missing="5100";
    int c=0;

    int pos=linearSearch(records,N,existing,c);
    cout<<existing<<(pos>=0?" found":" not found")
        <<"; comparisons="<<c<<"\n";

    pos=linearSearch(records,N,missing,c);
    cout<<missing<<(pos>=0?" found":" not found")
        <<"; comparisons="<<c<<"\n";

    cout<<"\n--- PART 4B: BINARY SEARCH ---\n";
    sortByID(records,N);

    cout<<"Sorted IDs: ";
    for(int i=0;i<N;i++)cout<<records[i].id<<" ";
    cout<<"\n";

    cout<<"Search "<<existing<<":\n";
    pos=binarySearch(records,N,existing,c);
    cout<<(pos>=0?"Found":"Not found")
        <<"; comparisons="<<c<<"\n";

    cout<<"Search "<<missing<<":\n";
    pos=binarySearch(records,N,missing,c);
    cout<<(pos>=0?"Found":"Not found")
        <<"; comparisons="<<c<<"\n";

    return 0;
}
