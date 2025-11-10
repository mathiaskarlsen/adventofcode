from itertools import combinations

input_path = "inputs/08.txt"
antenna_map = []
with open(input_path) as input_file:
    for line in input_file:
        antenna_map.append(line.strip())
MAP_WIDTH = len(antenna_map[0])
MAP_HEIGHT = len(antenna_map)
frequencies = set()
for line in antenna_map:
    line = set(list(line))
    line.remove('.')
    frequencies |= line

# Part 1
unique_antinode_locations = set()
for frequency in frequencies:
    antenna_locations = []
    for y, line in enumerate(antenna_map):
        x = 0
        while x >= 0:
            x = line.find(frequency, x)
            if x >= 0:
                antenna_locations.append((y, x))
                x += 1
    for antenna1, antenna2 in combinations(antenna_locations, r=2):
        difference = (antenna2[0] - antenna1[0], antenna2[1] - antenna1[1])
        potential_antinode_location1 = (antenna1[0] - difference[0], antenna1[1] - difference[1])
        potential_antinode_location2 = (antenna2[0] + difference[0], antenna2[1] + difference[1])
        if potential_antinode_location1[0] in range(MAP_HEIGHT) and potential_antinode_location1[1] in range(MAP_WIDTH):
            unique_antinode_locations.add(potential_antinode_location1)
        if potential_antinode_location2[0] in range(MAP_HEIGHT) and potential_antinode_location2[1] in range(MAP_WIDTH):
            unique_antinode_locations.add(potential_antinode_location2)
print(len(unique_antinode_locations))

# Part 2
unique_antinode_locations = set()
for frequency in frequencies:
    antenna_locations = []
    for y, line in enumerate(antenna_map):
        x = 0
        while x >= 0:
            x = line.find(frequency, x)
            if x >= 0:
                antenna_locations.append((y, x))
                x += 1
    for antenna1, antenna2 in combinations(antenna_locations, r=2):
        difference = (antenna2[0] - antenna1[0], antenna2[1] - antenna1[1])
        i = 0
        while True:
            antinode_location = (antenna1[0] + difference[0]*i, antenna1[1] + difference[1]*i)
            if antinode_location[0] in range(MAP_HEIGHT) and antinode_location[1] in range(MAP_WIDTH):
                unique_antinode_locations.add(antinode_location)
                i += 1
            else: break
        i = 0
        while True:
            i -= 1
            antinode_location = (antenna1[0] + difference[0]*i, antenna1[1] + difference[1]*i)
            if antinode_location[0] in range(MAP_HEIGHT) and antinode_location[1] in range(MAP_WIDTH):
                unique_antinode_locations.add(antinode_location)
            else: break
print(len(unique_antinode_locations))


