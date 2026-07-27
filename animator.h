#pragma once


#include <chrono>
#include <functional>
#include <vector>

#include <wx/wx.h>

#include "animatedvalue.h"


class Animator : public wxEvtHandler
{
public:
    Animator();
    void SetAnimatedValues(const std::vector<AnimatedValue>& values);
    const std::vector<AnimatedValue>& GetAnimatedValues() const;

    // prendono in ingresso una funzione che viene chiamata ad ogni iterazione 
    // dell'animazione e una funzione che viene chiamata quando l'animazione si ferma
    void SetOnIteration(const std::function<void()>& onIter);
    void SetOnStop(const std::function<void()>& onStop);
    
    void Start(double durationMs);
    void Stop();
    void Reset();

    bool IsRunning() const;

private:
    void OnTimer(wxTimerEvent& event);

    wxTimer timer;

    std::vector<AnimatedValue> animatedValues;

    std::function<void()> onIter;
    std::function<void()> onStop;

    std::chrono::steady_clock::time_point startTime;
    double DurataTotaleAnimazione = 0.0;
};