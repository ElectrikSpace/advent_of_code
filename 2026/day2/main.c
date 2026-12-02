#include <stdint.h>

extern void putc(char c);

static void write_u32(uint32_t number)
{
    char digits[10]; /* 2^32 - 1 = 4294967295 needs 10 digits */
    uint8_t n = 0;

    if (number == 0) {
        putc('0');
        return;
    }

    while (number > 0) {
        digits[n++] = '0' + (number % 10);
        number /= 10;
    }

    while (n > 0)
        putc(digits[--n]);
}

static void writeln_u32(uint32_t number)
{
  write_u32(number);
  putc('\r');
  putc('\n');
}


static const char waypoints[] = "roygbv";
static const char program[] = "ggrrogvobgovroggbvrbgvogbbbgrbrbrbrbgoorggborbvbgggvrrbvovgboggbbororgrbovgbrrorrobrrobvrvrrgrbbbbrggorbrrggggrgobrvrgrggrorggrrgrrggrrrogorrrrrbobrrobrorvrovggvgobbrgrbogbrvrgobbbbrrgovrrbgrvvgvbggrrrrgbvggogorbrvrrobbrrrgvggogrogbboorrbbrbbbrgrrbrgorborrbvrrbrvbrrborbbrrvrrbbobrvbbgbrovrggogrrgbgvoobrbbrgborbgrvvgrrogrvgbobvvbvbgrgrggrobororooorrogrbgbobrvorgbroobbovrrrrbvrbbbbgrbrrrrogrgboobbbrrborgbboobgroorgorbrggogorvbbrgggvbrbvvbrbvrbbggbggrrrgorrgrooggbobbbovrgborgrbrobrogbbbbrrovggvbrbrovbbrggvrvbvrbbgrovrgggbbvoooggggggbobboorobrbvgrgroovoobrvgrrorgboorovbobbvobrgrobrrrrbgrgrbrbobbbrrovrvoogbvgrorvggogbrgrgvbvgobggrbgrbogrbobobgrggrrrgborggoobbovrgbobbvororbgggrbgbbbbobobborovbrbbbvgrrgobrorbbrboggvbbgbrbogvogorvrvrgovgrggrrvvgrggbgbborbrborbrbggogrbrgbgbvbbgorrrbovbbgogrgrroborborvgbrrgvggbrbgrgbbrrrroggbvobrbrgobgrrgvggrborrrvrgobrrgobvggvbobgbrrbgoogobgvobbrbovobgorrgbbgbbgrrrvbvbgrovgrrbovovgrrgogrvboroorvrbrbrorbgrrbrrobbovgvrrborrgvbbroorggvoggrgbrbggrgbbvggrgrgrbvoogrgrbrvgbvbovbgborrr";

uint32_t step1(void) {
  const uint8_t nb_waypoints = sizeof(waypoints) - 1;
  const uint16_t program_size = sizeof(program) - 1;

  uint8_t indice = 0;
  uint16_t pc = 0;
  uint32_t jumps = 0;
  while (pc < program_size) {
    char target_color = program[pc];
    if (waypoints[indice] == target_color)
      jumps += nb_waypoints;
    while (waypoints[indice] != target_color) {
      indice++;
      jumps++;
      if (indice == nb_waypoints)
        indice = 0;
    }
    pc++;
  }
  
  return jumps;
}

uint32_t step2(void) {
  const uint8_t nb_waypoints = sizeof(waypoints) - 1;
  const uint16_t program_size = sizeof(program) - 1;

  uint16_t counts[6];
  for (uint8_t i = 0; i < nb_waypoints; i++)
    counts[i] = 0;

  for (uint16_t pc = 0; pc < program_size; pc++) {
    char color = program[pc];
    uint8_t indice = 0;
    while (waypoints[indice] != color)
      indice++;
    counts[indice]++;
  }

  int16_t jumps = counts[0] * nb_waypoints;
  int8_t indice = nb_waypoints - 1;
  while (indice > 0) {
    if (counts[indice] > 0) {
      jumps += nb_waypoints - 1;
      jumps += (counts[indice]-1)*nb_waypoints;
    }
    else
      jumps--;
    indice--;
  }
  return (uint16_t) jumps;
}

void main(void) {
  writeln_u32(step1());
  writeln_u32(step2());
}
