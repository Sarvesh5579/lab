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

void* square(void* arg){
    int *num=(int*)arg;
    int *res=new int;
    *res=(*num)*(*num);
    return res;
}

int main(){
    pthread_t th[5];
    int arr[5]={1,2,3,4,5};

    for(int i=0;i<5;i++){
        pthread_create(&th[i],NULL,square,&arr[i]);
    }

    int sum=0;

    for(int i=0;i<5;i++){
        void* ret;
        pthread_join(th[i],&ret);
        int *val=(int*)ret;
        sum+=*val;
        delete val;
    }

    cout<<sum;

    return 0;
})";

    out<<"\n"<<code;

    out.close();

    return 0;
}