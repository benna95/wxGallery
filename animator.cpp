#include <stdexcept>

#include "animator.h"

Animator::Animator()
{
    timer.SetOwner(this);
    Bind(wxEVT_TIMER, &Animator::OnTimer, this);
}

void Animator::SetAnimatedValues(const std::vector<AnimatedValue>& values)
{
    animatedValues = values;
}

const std::vector<AnimatedValue>& Animator::GetAnimatedValues() const
{
    return animatedValues;
}

void Animator::SetOnIteration(const std::function<void()>& onIter)
{
    this->onIter = onIter;
}

void Animator::SetOnStop(const std::function<void()>& onStop)
{
    this->onStop = onStop;
}

void Animator::Start(double durationMs)
{
    if (animatedValues.empty())
        throw std::runtime_error("No animated values");

    if (durationMs <= 0)
        throw std::runtime_error("Duration must be positive");

    DurataTotaleAnimazione = durationMs;
    startTime = std::chrono::steady_clock::now();

    timer.Start(10);
}

void Animator::Stop()
{
    timer.Stop();

    if (onStop)
        onStop();
}

void Animator::Reset()
{
    for (auto& value : animatedValues)
    {
        value.onValueChanged(&value, 0.0, value.startValue);
    }
}


bool Animator::IsRunning() const
{
    return timer.IsRunning();
}

void Animator::OnTimer(wxTimerEvent& event)
{
    auto now = std::chrono::steady_clock::now();

    auto tempoTrascorso = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - startTime).count();

    if (tempoTrascorso >= DurataTotaleAnimazione)
    {
        Stop();
        return;
    }

    double tNorm = tempoTrascorso / DurataTotaleAnimazione;

    for (auto& value : animatedValues)
    {
        double valoreInterpolato =
            value.easingFunction(value.startValue, value.endValue, tNorm);

        value.onValueChanged(&value, tNorm, valoreInterpolato);
    }

    if (onIter)
        onIter();
}