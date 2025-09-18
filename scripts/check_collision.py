import os
import sys
import subprocess
import itertools

def genwords(max_length):
    letters = 'abcdefghijklmnopqrstuvwxyz'

    for length in range(1, max_length + 1):
        for combination in itertools.product(letters, repeat=length):
            yield ''.join(combination)

max_length = 6

def main(args):
    if (len(args) < 2):
        print(f"Not enough arguments")
        return 1

    stats = {}
    for word in genwords(max_length):
        result = subprocess.run([ args[1], word ],
                                capture_output=True,
                                text=True)
        h = result.stdout.strip()
        if h in stats:
            print("============ Collision!!! ============")
            print(f"These words yield the same hash: {stats[h]}")
            stats[h].append(word)
        else:
            stats[h] = [ word ]

        print(result.stdout.strip())
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
