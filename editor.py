import re
import argparse

def replacer(s: str) ->str:
    line = s
    line = re.sub(r'__STACK__', 'NAME##_', line)
    line = re.sub(r'STACKNAME', 'NAME', line)
    line = re.sub(r'\/\*\!REMOVE\*\/(.*)', '', line)
    line = re.sub(r'\/\*\!ADD\*\/\/\*(.*)\*\/', '\\1', line)

    return line


parser = argparse.ArgumentParser(description="Preprocess .c file into define-based .h file")
parser.add_argument("-i", "--input",  type=str, help="File to read")
parser.add_argument("-o", "--output", type=str, help="File to write")

args = parser.parse_args()


with open(args.input, "r") as input:
    max_length = max(map(lambda x: len(replacer(x)), input.readlines()))


with open(args.input, "r") as input:
    with open(args.output, "w") as output:

        print("/* AUTO GENERATED\n   TO EDIT SEE \"Editing\" in README.md */", file=output)
        do_slashes = False
        skip_next = False

        for line in input.readlines():

            if skip_next:
                skip_next = False
                continue

            line = replacer(line)

            if(re.match(r'\/\*\!START\*\/', line)):
                do_slashes = True
                continue
            if(re.match(r'\/\*\!END\*\/', line)):
                do_slashes = False
                continue
            if(re.match(r'\/\*\!REMOVENEXT\*\/', line)):
                skip_next = True
                continue
            
            if do_slashes: 
                line = line[:-1] + " "*(max_length + 5 - len(line)) + "\\\n"

            print(line, file=output, end="")

            
            
            