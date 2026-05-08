#include<bits/stdc++.h>
using namespace std;

int main(int argc,char* argv[]){

    if(argc<2){
        return 0;
    }

    string fileName=argv[1];

    ofstream out(fileName,ios::app);

    string code=R"xyz(#include <stdio.h>
#include <pthread.h>

void* thread_main(void* arg) {
    pthread_exit((void*)"Thread finished");
}

int main() {
    pthread_t thread;
    void* exit_status;
    pthread_create(&thread, NULL, thread_main, NULL);
    pthread_join(thread, &exit_status);
    return 0;
}
)xyz";

    out<<"\n"<<code;

    out.close();

    return 0;
}