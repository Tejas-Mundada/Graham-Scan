#include <iostream>
#include<cmath>
#include"coordinate.h"
#include"stack.h"
using namespace std;

int min_y(Coordinate* arr, int n){
    int index=0;
    for(int i=0;i<n;i++){
        if(arr[i].y==arr[index].y){
            if(arr[i].x<arr[index].x) index=i;
        }
        else if(arr[i].y<arr[index].y) index=i;
    }
    return index;
}

double calculateCosOfPolarAngle(Coordinate p, Coordinate a){
    double distance = sqrt((p.x-a.x)*(p.x-a.x) + (p.y-a.y)*(p.y-a.y)); 
    double adjacent = (a.x - p.x);
    double cosTheta = adjacent/distance; // cos decreasing hai 0 se pi me, sirf wo hi return karke usi ke basis pe sort kardunga
    return cosTheta;
}

void merge(Coordinate* arr, Coordinate p,int start, int mid, int end){
    int n1=mid-start+1;
    int n2= end-mid;

    Coordinate* arr_left= new Coordinate[n1];
    Coordinate* arr_right= new Coordinate[n2];

    for(int i=0;i<n1;i++) arr_left[i]=arr[start+i];
    for(int i=0;i<n2;i++) arr_right[i]=arr[mid+1+i];

    int i=0,j=0,left=start;

    while((i<n1)&&(j<n2)){
        if(calculateCosOfPolarAngle(p,arr_left[i])<calculateCosOfPolarAngle(p,arr_right[j]))
            arr[left++]=arr_right[j++];
        else arr[left++]=arr_left[i++];
    }

    while(i<n1) arr[left++]=arr_left[i++];
    while(j<n2) arr[left++]=arr_right[j++];

    delete[] arr_left;
    delete[] arr_right;
    return;
}

void merge_sort(Coordinate* arr, Coordinate p, int start, int end){
    if(start<end){
        int mid = start + (end-start)/2;
        merge_sort(arr,p,start,mid);
        merge_sort(arr,p,mid+1,end);
        
        merge(arr, p, start, mid, end);
    }
    return;
}

void sortOnPolarAngle(Coordinate *arr, Coordinate p, int n){
    merge_sort(arr,p,1,n-1);
}

double evaluateLine(Coordinate a, double Yintercept, double slopeOfLine){
    double answer = slopeOfLine*(a.x) - (a.y) + Yintercept;
    return answer;
}

bool isCCWRotation(Coordinate a, Coordinate b, Coordinate c){
    // this logic can be made better
    if(c.x == a.x){
        return b.x >= c.x;
    }
    if(c.y == a.y){
        return b.y >= c.y;
    }
    double slopeOfLine = (c.y - a.y)/(c.x-a.x);
    double Yintercept = c.y - slopeOfLine*(c.x);
    double Xintercept = -(Yintercept/slopeOfLine);
    // cout << " Xintercept is "<< Xintercept << " Y intercept is " << Yintercept << " Slope of lien is " << slopeOfLine<<endl;
    double a1 = evaluateLine(Coordinate(Xintercept+1,0),Yintercept,slopeOfLine);
    double a2 = evaluateLine(b,Yintercept,slopeOfLine);
    // cout << " a1 is " << a1 << " a2 is " <<a2 << endl;
    
    if(a1*a2 >= 0 && c.y >= a.y){
        return true;
    }
    else if(a1*a2 <= 0 && c.y <= a.y){
        return true;
    }
    else{
        return false;
    }   
}

bool isCCWRotation1(Coordinate a, Coordinate b, Coordinate c){
    double check= (b.x-a.x)*(c.y-b.y)-(c.x-b.x)*(b.y-a.y);
    if(check>0) return true;
    else return false;
}

void GrahamScan(Coordinate *arr, int n){

    int pivot_index=min_y(arr,n);
    Coordinate pivot = arr[pivot_index];

    arr[pivot_index]=arr[0];
    arr[0]=pivot;
    sortOnPolarAngle(arr,pivot,n);
    
    for(int i = 0; i < n; i++){
        // cout << "(" << arr[i].x << "," << arr[i].y << ")" << endl;
    }
    // cout << "The cos is " << calculateCosOfPolarAngle(pivot,arr[n-1]) << " For " << pivot.x << " AND " << arr[n-1].x << endl;;
    // Coordinate stackArray[n];
    Stack stack(n);
    // int stackSize = 0;
    // stackArray[stackSize++] = pivot;
    stack.push(pivot);

    // stackArray[stackSize++] = arr[1];
    stack.push(arr[1]);
    for(int i = 2; i < n; i++){
        if(isCCWRotation1(stack.top_2(),stack.top_1(),arr[i])){
            stack.push(arr[i]);
            // cout << " WE ARE CONSIDERING " << "(" << arr[i].x << "," << arr[i].y << ")" <<endl;
        }
        else{
            while(!isCCWRotation1(stack.top_2(),stack.top_1(),arr[i])){
                // cout << " UH OH popping " << "(" << stackArray[stackSize-1].x << "," << stackArray[stackSize-1].y << ")" << " due to CW rotation at " << "(" << arr[i].x << "," << arr[i].y << ")" << " and "<< "(" << stackArray[stackSize-2].x << "," << stackArray[stackSize-2].y << ")" << endl;
                stack.pop();
                if(stack._size() < 2){
                    cout << " The stack size has fallen below 2. This should not happen." << endl;
                    break;
                }
            }
            stack.push(arr[i]);
        }
    }
    for(int i = 0; i < stack._size(); i++){
        cout << "(" << stack.arr[i].x << "," << stack.arr[i].y << ")" << " ";
    }
}

void GrahamScan(Coordinate *arr){
    int pivot_index=min_y(arr,n);
    Coordinate pivot = arr[pivot_index];

    arr[pivot_index]=arr[0];
    arr[0]=pivot;
    sortOnPolarAngle(arr,pivot,n);
    // cout << "The cos is " << calculateCosOfPolarAngle(pivot,arr[n-1]) << " For " << pivot.x << " AND " << arr[n-1].x << endl;;
    Stack stack(n);
    stack.push(pivot);
    stack.push(arr[1]);
    int i  = 2;
    float zoom = 4.0f;
    float zoomY = -4.0f;
    int flag = 0;
    while(!WindowShouldClose()){
        BeginDrawing(); 
        ClearBackground(BLACK);

        if(i < n){
           if(flag == 0){
                for(int j = 0; j < stack._size()-1; j++){
                    DrawLine((stack.arr[j].x+100)*zoom, (stack.arr[j].y)*zoomY+700,(stack.arr[j+1].x+100)*zoom,(stack.arr[j+1].y)*zoomY+700, BLUE);
                }
                DrawLine((stack.top_1().x+100)*zoom, (stack.top_1().y)*zoomY+700,(arr[i].x+100)*zoom,(arr[i].y)*zoomY+700, GREEN);
                if(IsKeyPressed(KEY_SPACE)){
                    if(isCCWRotation(stack.top_2(),stack.top_1(),arr[i])){
                        stack.push(arr[i]);
                        flag = 1;
                    }
                    else{
                        flag = 2;
                    }
                }
                
           }
           else if(flag == 1){
                 for(int j = 0; j < stack._size()-1; j++){
                    DrawLine((stack.arr[j].x+100)*zoom, (stack.arr[j].y)*zoomY+700,(stack.arr[j+1].x+100)*zoom,(stack.arr[j+1].y)*zoomY+700, BLUE);
                }
                if(IsKeyPressed(KEY_SPACE)){
                    flag = 0;
                    i++;
                }
                
           }
           else if(flag == 2){
                    stack.pop();
                    flag = 0;    
           }

        }
        for(int k = 0; k < n; k++){
                DrawCircle((arr[k].x+100)*zoom,(arr[k].y)*(zoomY)+700,3,RED);
        }
        
        for(int j = 0; j < stack._size()-1;j++){
                DrawLine((stack.arr[j].x+100)*zoom, (stack.arr[j].y)*zoomY+700,(stack.arr[j+1].x+100)*zoom,(stack.arr[j+1].y)*zoomY+700, BLUE);
            }
        if(i == n)
            DrawLine((stack.top_1().x+100)*zoom,(stack.top_1().y)*zoomY+700,(stack.arr[0].x+100)*zoom,(stack.arr[0].y)*zoomY+700, BLUE);
        EndDrawing();
    }
    CloseWindow();
    
    for(int i = 0; i < stack._size(); i++){
        cout << "(" << stack.arr[i].x << "," << stack.arr[i].y << ")" << " ";
    }
}

int main(void){
    // Cordinates arr[n];
    // srand(time(0));
    // for(int i = 0; i < n; i++){
    //     arr[i].x = 1 + (rand() / (double)RAND_MAX) * 99;
    //     arr[i].y = 1 + (rand() / (double)RAND_MAX) * 99;
    // }
    int n = 20;
    Coordinate arr[20] = {
        {12.3471, 45.9283},
        {78.1245, 16.2398},
        {54.9823, 88.6712},
        {23.4109, 67.0021},
        {91.2254, 34.1987},
        {15.3348, 92.5476},
        {63.9012, 25.7844},
        {47.0183, 58.2901},
        {29.4537, 11.8395},
        {85.7764, 72.1128},
        {41.6298, 36.4821},
        {19.8853, 84.0032},
        {72.9341, 49.6619},
        {56.0284, 13.9447},
        {38.7192, 97.1184},
        {11.5027, 23.4509},
        {94.8721, 58.6670},
        {67.0443, 89.1235},
        {22.5618, 12.7834},
        {81.3940, 43.9982}
    };

    for(int i = 0; i < n; i++){
        // cout << "(" << arr[i].x << "," << arr[i].y << ")" << endl;
    }
    cout << " Starting Graham Scan " << endl;
    GrahamScan(arr,n);
    // cout << isCCWRotation(Cordinates(99.71,   99.432),Cordinates(76.2825, 48.8639),Cordinates(68.5721, 63.4963)) << endl;
    cout << endl << " End of program " << endl;

}