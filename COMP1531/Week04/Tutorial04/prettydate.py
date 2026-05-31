import sys

for line in sys.stdin:
    # string slicings
    hours = int(line[:2])
    minutes = int(line[2:])


    print(
        # for noon you want 12,                     for leading zeros at the end
        f"{(hours % 12 if hours != 12 else 12):02d}:{minutes:02d} "
        + ("PM" if hours // 12 else "AM")
    )