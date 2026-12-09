# Archive: development build with testing

This folder keeps everything used to test the project during development, so the test evidence
in DOCUMENTATION.md (sections 7 and 8) stays reproducible. It is NOT part of the finished program.

- `dev_build_with_test_mode/`  the full source as it was tested: includes test mode, the
  self-test suite (`selftest.cpp`) and the original 72-question bank (1 topic).
- `test_runs/`                 scripted inputs, their saved outputs and `TEST_RESULTS.md`.

To reproduce a run, compile the files in `dev_build_with_test_mode/` and feed an input file:

    g++ -std=c++17 -Wall -Wextra *.cpp -o adaptive_quiz
    Get-Content ..\test_runs\scenario_input.txt | .\adaptive_quiz.exe
