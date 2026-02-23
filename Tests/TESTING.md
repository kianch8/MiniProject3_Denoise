# Denoise Test Notes

The folder contains sample inputs that can be used to test the denoising program. The instructions are given below on how to run the tests. 

## How to Run Tests

1. Compile your program (in the terminal):
`g++ denoise.cpp -o denoise`

2. Choose an input file as the test case, and choose a mode (median/mean). Replace the placeholders {} with your desired input:
`./denoise tests/{input_file_name}.txt {output_file_name}.txt {mode}`

3. Run the test cases for both the median and mean, and compare to the expected file. For example:
`./denoise tests/small.txt output.txt median`
`./denoise tests/small.txt output.txt mode`

4. Repeat and test for the other test cases 
`./denoise tests/impulse.txt output.txt median`
`./denoise tests/impulse.txt output.txt mode`
`./denoise tests/border.txt output.txt median`
`./denoise tests/border.txt output.txt mode`

------------------------------------
## Expected Outputs

1. `small.txt`
**MEDIAN**
3 3
20 20 20
20 20 20
20 20 20

**MEAN**
3 3
17 17 17
17 17 17
17 17 17


2. `impulse.txt`
**MEDIAN**
5 5
50 50 50 50 50
50 50 50 50 50
50 50 50 50 50
50 50 50 50 50
50 50 50 50 50

**MEAN**
5 5
50 50 50 50 50
50 56 56 56 50
50 56 56 56 50
50 56 56 56 50
50 50 50 50 50


3. `border.txt`
**MEDIAN**
4 5
10 20 30 40 50
60 100 100 100 60
70 100 150 100 70
80 90 100 90 80

**MEAN**
4 5
37 50 63 55 50
88 102 112 102 88
115 128 137 128 115
85 100 107 100 85