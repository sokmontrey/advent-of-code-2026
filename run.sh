day=$1
part=$2
input_filename=$3

gcc -Wall -Wextra "./$day/$part.c" && ./a.out < "./$day/$input_filename.txt"
