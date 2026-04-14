#include <iostream>
#include <chrono>
#include "LinkedList.h"
#include "DynamicArray.h"

using namespace std;


int main() {
    // cout << "Start" << endl;

    int N = 100000;

    cout << "=== Benchmark: LinkedList vs DynamicArray ===" << endl;
    cout << "Elements: " << N << "\n\n";

    double time_list_pb, time_arr_pb;
    double time_list_pf, time_arr_pf;
    double time_list_im, time_arr_im;
    double time_list_find, time_arr_find;
    double time_list_popb, time_arr_popb;
    double time_list_popf, time_arr_popf;
    double time_list_rm, time_arr_rm;

    // zmienne do mierzenia czasu zeby nie pisac ciagle auto
    chrono::time_point<chrono::high_resolution_clock> start_time, end_time;

    // --- push_back ---
    LinkedList l1;
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) l1.addBack(i);
    end_time = chrono::high_resolution_clock::now();
    time_list_pb = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr1(16);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) arr1.addBack(i);
    end_time = chrono::high_resolution_clock::now();
    time_arr_pb = chrono::duration<double, micro>(end_time - start_time).count();

    // --- push_front ---
    LinkedList l2;
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) l2.addFront(i);
    end_time = chrono::high_resolution_clock::now();
    time_list_pf = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr2(16);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) arr2.addFront(i);
    end_time = chrono::high_resolution_clock::now();
    time_arr_pf = chrono::duration<double, micro>(end_time - start_time).count();

    // --- insert middle ---
    LinkedList l3;
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) l3.insertAt(l3.getSize() / 2, i);
    end_time = chrono::high_resolution_clock::now();
    time_list_im = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr3(16);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) arr3.insertAt(arr3.getSize() / 2, i);
    end_time = chrono::high_resolution_clock::now();
    time_arr_im = chrono::duration<double, micro>(end_time - start_time).count();

    // --- find ---
    LinkedList l4;
    for (int i = 0; i < N; i++) l4.addBack(i);
    int step = N / 1000;

    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) l4.find(i * step);
    end_time = chrono::high_resolution_clock::now();
    time_list_find = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr4(16);
    for (int i = 0; i < N; i++) arr4.addBack(i);

    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < 1000; i++) arr4.find(i * step);
    end_time = chrono::high_resolution_clock::now();
    time_arr_find = chrono::duration<double, micro>(end_time - start_time).count();

    // --- pop_back ---
    LinkedList l5;
    for (int i = 0; i < N; i++) l5.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) l5.removeBack();
    end_time = chrono::high_resolution_clock::now();
    time_list_popb = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr5(16);
    for (int i = 0; i < N; i++) arr5.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) arr5.removeBack();
    end_time = chrono::high_resolution_clock::now();
    time_arr_popb = chrono::duration<double, micro>(end_time - start_time).count();

    // --- pop_front ---
    LinkedList l6;
    for (int i = 0; i < N; i++) l6.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) l6.removeFront();
    end_time = chrono::high_resolution_clock::now();
    time_list_popf = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr6(16);
    for (int i = 0; i < N; i++) arr6.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    for (int i = 0; i < N; i++) arr6.removeFront();
    end_time = chrono::high_resolution_clock::now();
    time_arr_popf = chrono::duration<double, micro>(end_time - start_time).count();

    // --- remove middle ---
    LinkedList l7;
    for (int i = 0; i < N; i++) l7.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    while (l7.getSize() > 0) l7.removeAt(l7.getSize() / 2);
    end_time = chrono::high_resolution_clock::now();
    time_list_rm = chrono::duration<double, micro>(end_time - start_time).count();

    DynamicArray arr7(16);
    for (int i = 0; i < N; i++) arr7.addBack(i);
    start_time = chrono::high_resolution_clock::now();
    while (arr7.getSize() > 0) arr7.removeAt(arr7.getSize() / 2);
    end_time = chrono::high_resolution_clock::now();
    time_arr_rm = chrono::duration<double, micro>(end_time - start_time).count();

    // wypisanie
    cout << "----------------------------------------------\n";
    cout << "Operation\t\tList (us)\tArray (us)\n";
    cout << "----------------------------------------------\n";
    cout << "addBack\t\t\t" << time_list_pb << "\t\t" << time_arr_pb << "\n";
    cout << "addFront\t\t" << time_list_pf << "\t\t" << time_arr_pf << "\n";
    cout << "insertMid\t\t" << time_list_im << "\t\t" << time_arr_im << "\n";
    cout << "find_x1000\t\t" << time_list_find << "\t\t" << time_arr_find << "\n";
    cout << "removeBack\t\t" << time_list_popb << "\t\t" << time_arr_popb << "\n";
    cout << "removeFront\t\t" << time_list_popf << "\t\t" << time_arr_popf << "\n";
    cout << "removeMid\t\t" << time_list_rm << "\t\t" << time_arr_rm << "\n";
    cout << "----------------------------------------------\n";

    return 0;
}