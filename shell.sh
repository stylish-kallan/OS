#!/bin/bash 
echo "Program has started." 
name="XXX" 
age=19 
echo "Hello $name, you are $age years old" 
# Comparison operators: -eq, -ne, -lt, -le, -gt, -ge 
# String comparison: =, != 
# Logical operators: &&, || 
if [ $age -gt 18 ]; then 
        echo "You are greater than 18" 
else 
        echo "You are under 18" 
fi 
echo "Program has ended."

#!/bin/bash 
for i in 1 2 3 4 5 
do 
  echo "Number: $i" 
done 

#!/bin/bash 
count=1 
while [ $count -le 5 ] 
do 
  echo "Count: $count" 
  ((count++)) 
done 

#!/bin/bash 
score=75 
if [ $score -ge 90 ]; then 
  echo "Grade: A" 
elif [ $score -ge 75 ]; then 
  echo "Grade: B" 
elif [ $score -ge 60 ]; then 
  echo "Grade: C" 
else 
  echo "Grade: F" 
fi 

#!/bin/bash 
read -p "Enter a grade (A/B/C): " grade 
case $grade in 
  A) 
    echo "Excellent!" 
    ;; 
  B) 
    echo "Good job!" 
    ;; 
  C) 
    echo "You passed." 
    ;; 
  *) 
    echo "Invalid grade" 
    ;; 
esac

# !/bin/bash 
read -p "Enter number: " n 
t=$n 
r=0 
while [ $t -gt 0 ] 
do 
        r=$(((r*10)+(t%10))) 
        t=$((t/10)) 
done 
if [ $r -eq $n ]; then 
        echo "$n is a palindrome" 
else 
        echo "$n is not a palindrome" 
fi 

# !/bin/bash 
read -p "Enter number: " n 
a=0 
b=1 
echo "Fibonacci Series up to $n terms:" 
for (( i=0; i<n; i++ )) 
do 
  echo -n "$a " 
  t=$((a + b)) 
  a=$b 
  b=$t 
done 
echo

#!/bin/bash
read -p "Enter number: " n
 factorial=1
 while [ $n -gt 0 ]; do
        factorial=$((factorial * n))
        n=$((n - 1))
 done
 echo "Factorial: $factorial"

  #!/bin/bash
 read -p "Enter a number: " num
 original=$num
 sum=0
 n=${#num}
 while [ $num -gt 0 ]; do
        digit=$((num % 10))
        power=$((digit ** n))
        sum=$((sum + power))
        num=$((num / 10))
 done
 if [ $sum -eq $original ]; then
        echo "$original is an Armstrong Number."
 else
        echo "$original is not an Armstrong Number."
 fi

 #!/bin/bash
 read -p "Enter year: " year
 if (( year % 4 == 0 )); then
        if (( year % 100 != 0 || year % 400 == 0 )); then
                echo "$year is a leap year."
        else
                echo "$year is not a leap year."
        fi
 else
        echo "$year is not a leap year."
 fi

 #!/bin/bash
 read -p "Enter the height of the triangle: " h
 read -p "Enter the base of the triangle: " b
 area=$((b * h / 2))
 echo "The area is $area"

 #!/bin/bash
 read -p "Enter text: " text
 vowel_count=$(echo "$text" | grep -o -i '[aeiou]' | wc -l)
 echo "The number of vowels are: $vowel_count"