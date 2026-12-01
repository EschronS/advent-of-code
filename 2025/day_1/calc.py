def rot(start, amount) -> tuple[int, int]:
    result = (start + amount + 100) % 100
    clicks = -1
    if amount > 0 and start + amount < 100:
        clicks = 0
    if amount < 0 and abs(amount) < start:
        clicks = 0
    if amount > 0 and start + amount >= 100:
        clicks = (start + amount) // 100
    if amount < 0 and abs(amount) >= start:
        clicks = (abs(start + amount) + 100) // 100
        if start == 0:
            clicks -= 1
    assert clicks >= 0
    return (result, clicks)


# print(rot(0, -5))
with open("input.txt", "r") as f:
    lines = f.readlines()
    moves = []
    for li in lines:
        li = li.replace("L", "-")
        li = li.replace("R", "")
        moves.append(int(li))
    # print(moves[:20])
    # print(numbers[:20])
    positions = [
        50,
    ]
    all_clicks = 0
    for i in range(len(moves)):
        spinned = rot(positions[i], moves[i])
        # print(spinned)
        positions.append(spinned[0])
        all_clicks += spinned[1]
    print("exact. at 0: ", positions.count(0))
    print("clicks: ", all_clicks)
