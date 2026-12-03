## Identified Problem

While reviewing my test program, I noticed that Tests 7 and 9 were automatically passing because they used a hardcoded value of 1. Even though my previous test results showed that both tests passed, neither was actually checking if memory was freed.

## Changes Made

I explained this issue to Copilot and asked it to compare the amount of available memory before and after freeing the blocks.

## Results

After applying the changes, I compiled and ran the program again. All 10 tests passed. Tests 7 and 9 now check whether the amount of available memory increases instead of automatically reporting a pass.