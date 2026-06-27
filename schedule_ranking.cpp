//Raghad Majed Shatnawi
//Shatha Khalaf Balaw
//Mais Smer Al Qudah


#include <iostream>
#include <vector>
#include <fstream>
#include<algorithm>
using namespace std;

struct process {
    string name;
   int arrival_time, process_time, rank, delay, turn_around_time, response_time, id;
};

int main() {
    //reading the input file
    int processesNum = 0;
    fstream input;
    input.open("in.txt", ios::in);
    input >> processesNum;
    vector<process> arrivedProcesses(processesNum);
    vector<process> result(processesNum);
    for (int i = 0; i < processesNum; i++)
    {
        input >> arrivedProcesses[i].name >> arrivedProcesses[i].arrival_time >> arrivedProcesses[i].process_time >> arrivedProcesses[i].rank;
        arrivedProcesses[i].id = i + 1;
    }
    input.close();

    // Sort by arrival time
    sort(arrivedProcesses.begin(), arrivedProcesses.end(), [](const process& a, const process& b) {
        return a.arrival_time < b.arrival_time;
        });

    //sorting algorithm 
    int timer = 0, temp = 0, min_rank = 0, EndTime = 0, ResponseTime = 0, TurnAroundTime = 0, Delay = 0;
    for (int i = 0; i < processesNum; i++)
    {
        temp = i;
        min_rank = arrivedProcesses[i].rank;
        if (timer < arrivedProcesses[i].arrival_time) timer = arrivedProcesses[i].arrival_time;  // if the first process started at time != 0

        for (int j = i + 1; j < processesNum; j++) {
            if ((arrivedProcesses[j].rank < min_rank) && (arrivedProcesses[j].arrival_time <= timer))
            {
                min_rank = arrivedProcesses[j].rank;
                temp = j;

            }
            else if ((arrivedProcesses[j].rank == min_rank) && (arrivedProcesses[j].arrival_time <= timer)) {
                if (arrivedProcesses[temp].arrival_time > arrivedProcesses[j].arrival_time)
                    temp = j;
                else if (arrivedProcesses[temp].arrival_time == arrivedProcesses[j].arrival_time) {
                    if (arrivedProcesses[temp].id < arrivedProcesses[j].id)temp = temp;
                }
            }

        }
        //calculating : turn around , delay and response time
        ResponseTime = timer - arrivedProcesses[temp].arrival_time;  //Start time - arrival time
        timer += arrivedProcesses[temp].process_time;                //updating the timer 
        EndTime = timer;                                                          
        TurnAroundTime = EndTime - arrivedProcesses[temp].arrival_time;
        Delay = TurnAroundTime- arrivedProcesses[temp].process_time;

        process finished{ arrivedProcesses[temp].name ,arrivedProcesses[temp].arrival_time,
            arrivedProcesses[temp].process_time,arrivedProcesses[temp].rank,Delay,TurnAroundTime,ResponseTime }; //creating new process(of the finished process) to insert to result vector
        result[i] = finished;
        if (temp != i) swap(arrivedProcesses[i], arrivedProcesses[temp]); //making sure it won't be considered in the next iterations 

    }
    // writing the result to output file
    fstream output;
    output.open("out.txt", ios::out);
    for (int i = 0; i < processesNum; i++)
        output << result[i].name << ": (response=" << result[i].response_time 
        << ", turnaround=" << result[i].turn_around_time << ", delay=" << result[i].delay << ")" << endl << endl;
    for (int i = 0; i < processesNum; i++) output << result[i].name;
    output << endl ;
    output.close();
    return 0;
}

