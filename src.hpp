
# ifndef _SJTU_CPP_FINAL_SRC_HPP_
# define _SJTU_CPP_FINAL_SRC_HPP_

# include "cpu.hpp"
# include "task.hpp"

namespace sjtu {
    // FCFS method based CPU.
    class CPU_FCFS : public CPU {
    private:
        uint current_task_index;
        
    public:
        CPU_FCFS() : CPU() {
            current_task_index = 0;
        }
        
        pair<CPUState, uint> run() override {
            // Remove completed tasks (time == 0)
            while (current_task_index < tasks.size() && tasks[current_task_index].time == 0) {
                current_task_index++;
            }
            
            // If no tasks available, CPU is idle
            if (current_task_index >= tasks.size()) {
                return make_pair(idle, 0);
            }
            
            // Execute current task for 1 time unit
            tasks[current_task_index].time--;
            
            // If task is completed, move to next task
            if (tasks[current_task_index].time == 0) {
                uint completed_task_id = tasks[current_task_index].task_id;
                current_task_index++;
                return make_pair(busy, completed_task_id);
            }
            
            // Task still has remaining time
            return make_pair(busy, tasks[current_task_index].task_id);
        }
    };

    // SRTF method based CPU.
    class CPU_SRTF : public CPU {
    private:
        uint current_executing_task;
        
    public:
        CPU_SRTF() : CPU() {
            current_executing_task = 0;
        }
        
        pair<CPUState, uint> run() override {
            // Remove completed tasks
            auto it = tasks.begin();
            while (it != tasks.end()) {
                if (it->time == 0) {
                    it = tasks.erase(it);
                } else {
                    ++it;
                }
            }
            
            // If no tasks available, CPU is idle
            if (tasks.empty()) {
                current_executing_task = 0;
                return make_pair(idle, 0);
            }
            
            // Find task with minimum remaining time
            uint min_time = tasks[0].time;
            uint min_index = 0;
            
            for (uint i = 1; i < tasks.size(); i++) {
                if (tasks[i].time < min_time) {
                    min_time = tasks[i].time;
                    min_index = i;
                }
            }
            
            // Execute the selected task for 1 time unit
            tasks[min_index].time--;
            current_executing_task = tasks[min_index].task_id;
            
            return make_pair(busy, current_executing_task);
        }
    };

    // priority method based CPU.
    class CPU_PRIORITY : public CPU {
    private:
        uint current_executing_task;
        
    public:
        CPU_PRIORITY() : CPU() {
            current_executing_task = 0;
        }
        
        pair<CPUState, uint> run() override {
            // Remove completed tasks
            auto it = tasks.begin();
            while (it != tasks.end()) {
                if (it->time == 0) {
                    it = tasks.erase(it);
                } else {
                    ++it;
                }
            }
            
            // If no tasks available, CPU is idle
            if (tasks.empty()) {
                current_executing_task = 0;
                return make_pair(idle, 0);
            }
            
            // Find task with highest priority (lowest priority value)
            uint min_priority = tasks[0].priority;
            uint min_index = 0;
            
            for (uint i = 1; i < tasks.size(); i++) {
                if (tasks[i].priority < min_priority) {
                    min_priority = tasks[i].priority;
                    min_index = i;
                }
            }
            
            // Execute the selected task for 1 time unit
            tasks[min_index].time--;
            current_executing_task = tasks[min_index].task_id;
            
            return make_pair(busy, current_executing_task);
        }
    };
}

# endif
