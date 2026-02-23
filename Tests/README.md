## A Note on Copilot Usage

I used Copilot to assist with the logic development of the 3x3 filter neighborhood operationsand, and the syntax and language for reading and writing text files. 

I wrote and drafted every function, then used Copilot to verify the syntax and help with unfamiliar functions (eg. infile, outfile). Some of the comments in the code were also paraphrased from Copilot suggestions.

One of the suggestions from Copilot was to use the `infile.close()` command to close files after writing them. Copilot also noticed some grey areas with my error-checking logic, such as checking for the number of arguments from the input. 

## Example Terminal Output
`./denoise Tests/small.txt output.txt median`
Before Statistics:
Min:    10
Max:    30
Mean:   16.6667

After Statistics:
Min:    20
Max:    20
Mean:   20

Denoising complete. Output saved to output.txt
