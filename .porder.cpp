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
using namespace std;
pthread_mutex_t mutex1;
int turn=0;

void* f(void *arg){
    int *i=(int*)arg;
    int *res=new int;
    while(*i!=turn){}
    pthread_mutex_lock(&mutex1);
    *res=*i;
    turn++;
    pthread_mutex_unlock(&mutex1);
    delete (int*)arg;
    return (void*)res;
}

int main(){
    pthread_t p[5];
    pthread_mutex_init(&mutex1,NULL);
    for(int i=0;i<5;i++){
        int *idx=new int(i);
        pthread_create(&p[i],NULL,f,idx);
    }
    for(int i=0;i<5;i++){
        int *ans;
        pthread_join(p[i],(void**)&ans);
        cout<<*ans<<" ";
        delete ans;
    }
    pthread_mutex_destroy(&mutex1);
    return 0;
})";

    out<<"\n"<<code;

    out.close();

    return 0;
}