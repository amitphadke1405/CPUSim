#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include<sstream>
#include<queue>
#include<bits/stdc++.h>
using namespace std;
class Task
{public : 
    string id;
    int bt; //bt=bursttime
    vector<string> requests;
    Task(string s,int t,vector<string>& v)
    {id=s;
        bt=t;
        requests=v;
    }
};
class Cache
{
public:
    queue<string> L1, L2, L3;
    int c1, c2, c3; //capacities

    Cache(int cap1, int cap2, int cap3)
    {
        c1 = cap1;
        c2 = cap2;
        c3 = cap3;
    }
    // check if element exists in queue
    bool contains(queue<string> q, string block)
    {
        while (!q.empty())
        {
            if (q.front() == block)
                return true;
            q.pop();
        }
        return false;
    }
    void insert(string block)
    {// insert in L1
        string evicted1 = "";
    if(!contains(L1, block))
     {
      if(L1.size() == c1)
       {
         evicted1 = L1.front();
         L1.pop();
       }
          L1.push(block);
    }
        // move evicted block to L2
    if(evicted1 != "")
     {string evicted2 = "";
          if(!contains(L2, evicted1))
         {   if(L2.size() == c2)
             {  evicted2 = L2.front();
             L2.pop();
             }
             L2.push(evicted1);
          }
            // move L2 eviction to L3
            if(evicted2 != "")
            {if(!contains(L3, evicted2))
                {
                 if(L3.size() == c3)
                 L3.pop();     // discard oldest

                 L3.push(evicted2);
                }
            }
        }
    }
    void printQueue(queue<string> q)
   {
    cout << "[";
    while(!q.empty())
    {
        cout << q.front();
        q.pop();
        if(!q.empty()) cout << ", ";
    }
    cout << "]";
   }
   int access(string block)
   {
    // Check L1
    cout<<"L1: ";
    printQueue(L1);
    if(contains(L1, block))
    {
        cout<<" -> HIT"<<endl;
        return 1;
    }
    cout<<" -> MISS"<<endl;
    // Check L2
    cout<<"L2: ";
    printQueue(L2);
    if(contains(L2, block))
    {
        cout<<" -> HIT"<<endl;
        insert(block);
        return 2;
    }

    cout<<" -> MISS"<<endl;
    // Check L3
    cout<<"L3: ";
    printQueue(L3);

    if(contains(L3, block))
    {
        cout<<" -> HIT"<<endl;
        insert(block);
        return 3;
    }
    cout<<" -> MISS"<<endl;
    // RAM fetch
   cout<<"Fetching from RAM"<<endl;
    insert(block);
    cout<<"L1: ";
    printQueue(L1);
    cout<<endl;
    cout<<"L2: ";
    printQueue(L2);
    cout<<endl;
    cout<<"L3: ";
    printQueue(L3);
    cout<<endl;
    return 4;
    }
};

bool cmp(Task a, Task b)
{ return a.bt<b.bt;}


int main()
{ifstream file("input_task2.txt");
    if(!file)
    {cout<<"ERROR"<<endl;
       return 0;
    }
     vector<Task> tasks;
    string s;
    while(getline(file,s))
    {stringstream ss(s);
        string temp;         // for TASK, BURST, MEM
        string taskId;
        int burst;
        vector<string> mem;
        ss >> temp;          // TASK
        ss >> taskId;        // T1
        ss >> temp;          // BURST
        ss >> burst;         // 5
        ss >> temp;          // MEM
        string block;
        while(ss >> block)   // reads M1 M4 M7 ...
        {
            mem.push_back(block);
        }

        Task t(taskId, burst, mem);
        tasks.push_back(t);
    }
    file.close();
    long long cycle = 0;
    long long stage=1;
    sort(tasks.begin(),tasks.end(),cmp);  //soring for SJF based on bt
    int l1hits = 0;
    int l2hits = 0;
    int l3hits = 0;
    int ramhits = 0;
    Cache c(32,128,512);
    for(auto &t : tasks)
   { 

   cycle += t.bt;      //CPU execution cost

    for(auto block : t.requests)
    {
        cout<<"\nCycle "<<stage<<" - Running: "<<t.id<<" Requesting: "<<block<<endl;
        int level = c.access(block);
        if(level == 1)
        {  l1hits++;
            cycle += 4;
        }
        else if(level == 2)
        {  l2hits++;
            cycle += 12;
        }
        else if(level == 3)
        { l3hits++;
            cycle += 40;
        }
        else
        { ramhits++;
            cycle += 200;
        }
        stage++;
    }
    cout << t.id << " completed"<<endl;
   }
   cout<<"\n================ FINAL RESULTS ================\n";
    cout<<"Scheduler Used    : SJF"<<endl; 
    cout<<"Total Cycles      : "<<cycle<<endl;
    cout<<"Tasks Completed   : "<<tasks.size()<<endl;
    cout<<"RAM Accesses      : "<<ramhits<<endl;
    cout<<"L1 Hits           : "<<l1hits<<endl;
    cout<<"L2 Hits           : "<<l2hits<<endl;
    cout<<"L3 Hits           : "<<l3hits<<endl;
    cout<<"=============================================="<<endl;
return 0;
} 