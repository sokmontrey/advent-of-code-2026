day=$1
part=$2

input_filename=""

if [[ "$3" == "test" ]]; then
    input_filename="test.txt"
else 
    input_filename="input.txt"
fi

gcc -Wall -Wextra "./$day/$part.c" && ./a.out < ./$day/$input_filename
