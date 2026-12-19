# data-structures-and-algorithms
  
What was the problem you were solving?

- The advisors at ABCU needed a program that could load a list of computer science courses from a file, print them in alphanumeric order, and look up and individual course along with its prerequisites. The goal was to figure out which data structure would handle those tasks best.


How did you approach the problem?

- I began by writing pseudocode for three different structures - vector, hash table, and binary search tree - so I could see how each one would handle loading the data, searching, and printing a sorted list. Data structures are significant as the choice changes how fast the program runs and how easy certain operations are. A structure that makes searching fast may make sorting harder, and vice versa. Comparing them side by side allowed me to see the trade-offs clearly.


How did you overcome roadblocks?

- The biggest problem I had was ensuring the loading process was solid. At first, I had left the program in a half-loaded state if the file had errors. I fixed that by building everything into a temporary structure first and only swapping in after the file had passed validation. I also had to go back and add more clear runtime charts so the Big-O analysis actually showed the line-by-line work.


How has this expanded the way you design software?

- I used to jump straight into coding and development. Now, I spend more time thinking about the operations the program needs most, and picking a structure that fits those operations before writing much code. It has also made me more careful about edge cases such as duplicate course numbers or missing prerequisites.


How has this changed the way you write maintainable, readable, and adaptable programs?

- I started paying closer attention to keeping the code organized - clear class structure, helper functions, and comments that explain the "why". Using a temporary structure during loading made the code more robust. Choosing the binary search tree also forced me to think about what would happen if the data set grew, so design feels more adaptable than just picking whichever seemed easier in the moment. 
