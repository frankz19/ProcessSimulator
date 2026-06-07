#define GL_SILENCE_DEPRECATION

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include "SimulationEngine.h"
#include "FCFSScheduler.h"
#include "RandomScheduler.h"
#include "SJFScheduler.h"
#include "PriorityScheduler.h"
#include "RoundRobinScheduler.h"
#include "SRTFScheduler.h"
#include "PreemptivePriorityScheduler.h"
#include "ProcessGenerator.h"

#include <iostream>
#include <vector>
#include <string>

int main() {
    if (!glfwInit()) return -1;
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(1400, 800, "OS Process Simulator", NULL, NULL);
    if (!window) { 
        glfwTerminate(); 
        return -1; 
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    int currentAlgorithm = 0;
    const char* algorithms[] = { 
        "FCFS (Non-Preemptive)", "SJF (Non-Preemptive)", "Random (Non-Preemptive)", 
        "Priority (Non-Preemptive)", "Round Robin (Preemptive)", 
        "SRTF (Preemptive)", "Priority (Preemptive)" 
    };

    const char* algorithmDescriptions[] = {
        "First-Come, First-Served: Executes processes in the exact order of their arrival.",
        "Shortest Job First: Selects the process with the smallest execution time.",
        "Random: Selects the next process randomly from the ready queue.",
        "Priority: Executes the process with the highest priority (lower value).",
        "Round Robin: Assigns a fixed time quantum to each process in a cyclic order.",
        "Shortest Remaining Time First: Preempts the running process if a new one is shorter.",
        "Preemptive Priority: Preempts the running process if a higher priority one arrives."
    };

    // CORRECCIÓN 1: Usamos arreglos para evitar sobreescritura de memoria
    int quantum = 3;
    int burstRange[2] = {2, 10}; 
    int ioRange[2] = {1, 5};
    int maxPriority = 5;
    
    int manualArrivalTime = 0;
    bool useCurrentTimeForArrival = true;

    bool isAutoRun = false;
    float autoRunSpeed = 0.5f; 
    float timeAccumulator = 0.0f;
    
    // CORRECCIÓN 2: Control global de IDs
    int globalProcessId = 1;

    std::unique_ptr<SimulationEngine> engine = std::make_unique<SimulationEngine>(std::make_unique<FCFSScheduler>());
    Process* runningProcess = nullptr;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- 1. CONTROL PANEL ---
        ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(450, 720), ImGuiCond_FirstUseEver);
        ImGui::Begin("Simulator Control Panel");
        
        ImGui::TextDisabled("Process Generation Parameters");
        // Ahora pasamos los arreglos correctamente
        ImGui::SliderInt2("Burst Time Range", burstRange, 1, 20);
        ImGui::SliderInt2("I/O Time Range", ioRange, 0, 10);
        ImGui::SliderInt("Max Priority", &maxPriority, 1, 10);
        ImGui::Separator();

        ImGui::TextDisabled("Algorithm Selection & Theory");
        ImGui::Combo("Algorithm", &currentAlgorithm, algorithms, IM_ARRAYSIZE(algorithms));
        ImGui::TextWrapped("%s", algorithmDescriptions[currentAlgorithm]);
        if (currentAlgorithm == 4) ImGui::SliderInt("Quantum", &quantum, 1, 10);

        if (ImGui::Button("Apply Algorithm & Reset Engine", ImVec2(-1, 0))) {
            switch(currentAlgorithm) {
                case 0: engine = std::make_unique<SimulationEngine>(std::make_unique<FCFSScheduler>()); break;
                case 1: engine = std::make_unique<SimulationEngine>(std::make_unique<SJFScheduler>()); break;
                case 2: engine = std::make_unique<SimulationEngine>(std::make_unique<RandomScheduler>()); break;
                case 3: engine = std::make_unique<SimulationEngine>(std::make_unique<PriorityScheduler>()); break;
                case 4: engine = std::make_unique<SimulationEngine>(std::make_unique<RoundRobinScheduler>(quantum)); break;
                case 5: engine = std::make_unique<SimulationEngine>(std::make_unique<SRTFScheduler>()); break;
                case 6: engine = std::make_unique<SimulationEngine>(std::make_unique<PreemptivePriorityScheduler>()); break;
            }
            runningProcess = nullptr;
            isAutoRun = false;
            globalProcessId = 1; // Reiniciamos los PIDs al cambiar de algoritmo
        }
        ImGui::Separator();
        
        ImGui::TextDisabled("Arrival & Execution Controls");
        ImGui::Checkbox("Arrival = Current Time", &useCurrentTimeForArrival);
        if (!useCurrentTimeForArrival) {
            ImGui::InputInt("Manual Arrival Ticks", &manualArrivalTime);
            if (manualArrivalTime < 0) manualArrivalTime = 0;
        }

        if (ImGui::Button("Generate Random Process", ImVec2(-1, 30))) {
            // Usamos los valores de los arreglos respetando mínimo y máximo
            int minB = std::min(burstRange[0], burstRange[1]);
            int maxB = std::max(burstRange[0], burstRange[1]);
            int minI = std::min(ioRange[0], ioRange[1]);
            int maxI = std::max(ioRange[0], ioRange[1]);

            ProcessGenerator generator(minB, maxB, minI, maxI, maxPriority);
            int arrival = useCurrentTimeForArrival ? engine->getCurrentTime() : manualArrivalTime;
            
            Process newProc = generator.generate(arrival);
            newProc.id = globalProcessId++; // Asignamos ID correcto secuencial
            
            engine->addProcess(newProc);
        }
        ImGui::Spacing();
        if (ImGui::Button("Next Tick (Manual Step)", ImVec2(-1, 30))) {
            runningProcess = engine->tick();
        }
        ImGui::Checkbox("Enable Auto-Run", &isAutoRun);
        if (isAutoRun) {
            ImGui::SliderFloat("Seconds per Tick", &autoRunSpeed, 0.05f, 2.0f);
            timeAccumulator += ImGui::GetIO().DeltaTime;
            if (timeAccumulator >= autoRunSpeed) {
                runningProcess = engine->tick();
                timeAccumulator = 0.0f;
            }
        }
        ImGui::End();

        // --- 2. SYSTEM STATE PANEL ---
        ImGui::SetNextWindowPos(ImVec2(480, 20), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(400, 180), ImGuiCond_FirstUseEver);
        ImGui::Begin("System State & CPU");
        ImGui::Text("System Clock: %d Ticks", engine->getCurrentTime());
        ImGui::Separator();
        if (runningProcess) {
            ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "CPU STATUS: RUNNING");
            ImGui::Text("Active Process ID: %d", runningProcess->id);
            ImGui::Text("Time Remaining: %d ticks", runningProcess->remainingTime);
        } else {
            ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "CPU STATUS: IDLE");
        }
        ImGui::End();

        // --- 3. METRICS PANEL ---
        ImGui::SetNextWindowPos(ImVec2(480, 210), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(400, 250), ImGuiCond_FirstUseEver);
        ImGui::Begin("Simulation Metrics & Statistics");
        const auto& metrics = engine->getMetrics();
        ImGui::Text("Total Execution: %d ticks", metrics.getTotalTime());
        ImGui::Text("Completed Processes: %d", metrics.getTotalCompletedProcesses());
        ImGui::ProgressBar(metrics.getCpuUtilization() / 100.0f, ImVec2(-1, 0), "CPU Utilization");
        
        ImGui::Spacing();
        
        if (ImGui::BeginTable("MetricsTable", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0); ImGui::Text("Avg Execution Time"); ImGui::TableSetColumnIndex(1); ImGui::Text("%.2f", metrics.getAverageExecutionTime());
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0); ImGui::Text("Avg Waiting Time"); ImGui::TableSetColumnIndex(1); ImGui::Text("%.2f", metrics.getAverageWaitingTime());
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0); ImGui::Text("Avg Turnaround Time"); ImGui::TableSetColumnIndex(1); ImGui::Text("%.2f", metrics.getAverageTurnaroundTime());
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0); ImGui::Text("Avg Blocked Time (I/O)"); ImGui::TableSetColumnIndex(1); ImGui::Text("%.2f", metrics.getAverageBlockTime());
            ImGui::TableNextRow(); ImGui::TableSetColumnIndex(0); ImGui::Text("Arrival Rate"); ImGui::TableSetColumnIndex(1); ImGui::Text("%.3f", metrics.getArrivalRate());
            ImGui::EndTable();
        }
        ImGui::End();

        // --- 4. QUEUES & MEMORY PANEL ---
        ImGui::SetNextWindowPos(ImVec2(890, 20), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(450, 720), ImGuiCond_FirstUseEver);
        ImGui::Begin("Process Queues (Memory)");
        
        const auto& processes = engine->getProcesses();
        
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "--- READY QUEUE ---");
        bool readyFound = false;
        for (const auto& p : processes) {
            if (p->state == ProcessState::READY || p->state == ProcessState::NEW) {
                ImGui::Text("PID: %d | Burst: %d | Remaining: %d | Prio: %d", p->id, p->burstTime, p->remainingTime, p->priority);
                readyFound = true;
            }
        }
        if (!readyFound) ImGui::TextDisabled("Empty");
        ImGui::Spacing();

        ImGui::TextColored(ImVec4(1.0f, 0.5f, 0.0f, 1.0f), "--- BLOCKED QUEUE (I/O) ---");
        bool blockedFound = false;
        for (const auto& p : processes) {
            if (p->state == ProcessState::BLOCKED) {
                ImGui::Text("PID: %d | Waiting on I/O...", p->id);
                blockedFound = true;
            }
        }
        if (!blockedFound) ImGui::TextDisabled("Empty");
        ImGui::Spacing();

        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "--- TERMINATED PROCESSES ---");
        bool termFound = false;
        for (const auto& p : processes) {
            if (p->state == ProcessState::TERMINATED) {
                ImGui::Text("PID: %d completed successfully.", p->id);
                termFound = true;
            }
        }
        if (!termFound) ImGui::TextDisabled("Empty");

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}