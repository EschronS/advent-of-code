from collections import Counter

nums = []
with open("input.txt", "r") as file:
    for line in file:
        nums.append(int(line))
most_com = [x[0] for x in Counter(nums).most_common(3)]
print(
    f"idx: {most_com[0]}  {most_com[1]}  {most_com[2]} prod: {most_com[0] * most_com[1] * most_com[2]}",
)
