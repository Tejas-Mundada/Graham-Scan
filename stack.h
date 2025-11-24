#include<iostream>
#include"coordinate.h"
using namespace std;

class Stack{
    public:
        int capacity;
        int size;
        Coordinate* arr;

        Stack(int n){
            arr= new Coordinate[n];
            capacity=n;
            size=0;
        }

        void push(Coordinate c){
            arr[size++]=c;
        }

        void pop(){
            size--;
        }

        Coordinate top_1(){
            if(size>0) return arr[size-1];
            else return 0;
        }

        Coordinate top_2(){
            if(size>1) return arr[size-2];
            else return 0;
        }

        int _size(){
            return size;
        }
};