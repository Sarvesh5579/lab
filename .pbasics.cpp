#include<bits/stdc++.h>
using namespace std;

int main(int argc,char* argv[]){

    if(argc<2){
        return 0;
    }

    string fileName=argv[1];

    ofstream out(fileName,ios::app);

    string code=R"(#include<bits/stdc++.h>
#include<pthread.h>
#include<unistd.h>
using namespace std;
int globalVar=100;
class NodeData{
public:
    vector<int>v;
};
void* solve(void* arg){
    NodeData*d=(NodeData*)arg;
    int* ans=new int(0);
    for(int x:d->v){
        *ans+=x;
    }
    globalVar+=*ans;
    cout<<pthread_self()<<endl;
    cout<<getpid()<<endl;
    cout<<*ans<<endl;
    cout<<globalVar<<endl;
    sleep(2);
    return ans;
}
int main(){
    pthread_t th[2];
    NodeData a,b;
    a.v={1,2,3,4,5};
    b.v={10,20,30,40,50};
    pthread_create(&th[0],NULL,solve,&a);
    pthread_create(&th[1],NULL,solve,&b);
    int *x,*y;
    pthread_join(th[0],(void**)&x);
    pthread_join(th[1],(void**)&y);
    cout<<*x<<endl;
    cout<<*y<<endl;
    cout<<globalVar<<endl;
    delete x;
    delete y;
    return 0;
})";

    out<<"\n"<<code;

    out.close();

    return 0;
}