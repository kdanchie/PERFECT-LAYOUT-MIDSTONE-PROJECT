#pragma once
class Timer {
public:
    // Constructor: Allows specifying a default number of seconds
    Timer(float initialDuration = 60.0f)
        : duration(initialDuration), timeRemaining(initialDuration), isPaused(false) {
    }

    // Set a new time and start over
    void Start(float newDuration) {
        duration = newDuration;
        timeRemaining = newDuration;
        isPaused = false;
    }

    // Reset to the originally set time
    void Reset() {
        timeRemaining = duration;
        isPaused = false;
    }

    // Called every frame; responsible for deducting time.
    void Update(float dt) {
        if (isPaused || timeRemaining <= 0.0f) {
            return;
        }

        timeRemaining -= dt;
        if (timeRemaining < 0.0f) {
            timeRemaining = 0.0f;
        }
    }

   
    // Pause / Resume (can be used for a pause menu)
    void SetPaused(bool paused) { isPaused = paused; }

    // State Queries (Getters)
    bool IsFinished() const { return timeRemaining <= 0.0f; }
    float GetRemainingTime() const { return timeRemaining; }

private:
    float duration;
    float timeRemaining;
    bool isPaused;
};