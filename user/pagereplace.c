#include "types.h"
#include "user.h"

#define MAX_FRAMES 5
#define REF_LEN 20

static int refs[REF_LEN] = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};

static void
print_frames(int *frames, int count)
{
  int i;

  printf(1, "Frames: ");
  for(i = 0; i < count; i++)
    printf(1, "%d ", frames[i]);
  printf(1, "\n");
}

static int
fifo_faults(int frames)
{
  int current[MAX_FRAMES];
  int order[MAX_FRAMES];
  int head = 0, tail = 0;
  int count = 0;
  int faults = 0;
  int i;

  for(i = 0; i < REF_LEN; i++){
    int page = refs[i];
    int hit = 0;
    int j;

    for(j = 0; j < count; j++)
      if(current[j] == page){
        hit = 1;
        break;
      }
    if(hit){
      printf(1, "Reference %d: HIT\n", page);
      print_frames(current, count);
      continue;
    }

    faults++;
    if(count < frames){
      current[count] = page;
      order[tail] = page;
      tail = (tail + 1) % frames;
      count++;
    } else {
      int evicted = order[head];
      int idx;
      for(idx = 0; idx < count; idx++)
        if(current[idx] == evicted)
          break;
      current[idx] = page;
      order[head] = page;
      head = (head + 1) % frames;
    }
    printf(1, "Reference %d: FAULT\n", page);
    print_frames(current, count);
  }
  return faults;
}

static int
lru_faults(int frames)
{
  int current[MAX_FRAMES];
  int count = 0;
  int faults = 0;
  int i;

  for(i = 0; i < REF_LEN; i++){
    int page = refs[i];
    int hit = 0;
    int pos = 0;
    int j;

    for(j = 0; j < count; j++)
      if(current[j] == page){
        hit = 1;
        pos = j;
        break;
      }
    if(hit){
      for(j = pos; j > 0; j--)
        current[j] = current[j - 1];
      current[0] = page;
      printf(1, "Reference %d: HIT\n", page);
      print_frames(current, count);
      continue;
    }

    faults++;
    if(count < frames){
      current[count] = page;
      count++;
    } else {
      for(j = count - 1; j > 0; j--)
        current[j] = current[j - 1];
      current[0] = page;
    }
    printf(1, "Reference %d: FAULT\n", page);
    print_frames(current, count);
  }
  return faults;
}

static int
find_farthest(int *current, int count, int start)
{
  int best_index = 0;
  int best_distance = -1;
  int i, j;

  for(i = 0; i < count; i++){
    int next = -1;
    for(j = start; j < REF_LEN; j++)
      if(refs[j] == current[i]){
        next = j;
        break;
      }
    if(next == -1)
      return i;
    if(next > best_distance){
      best_distance = next;
      best_index = i;
    }
  }
  return best_index;
}

static int
optimal_faults(int frames)
{
  int current[MAX_FRAMES];
  int count = 0;
  int faults = 0;
  int i;

  for(i = 0; i < REF_LEN; i++){
    int page = refs[i];
    int hit = 0;
    int j;

    for(j = 0; j < count; j++)
      if(current[j] == page){
        hit = 1;
        break;
      }
    if(hit){
      printf(1, "Reference %d: HIT\n", page);
      print_frames(current, count);
      continue;
    }

    faults++;
    if(count < frames){
      current[count] = page;
      count++;
    } else {
      int replace = find_farthest(current, count, i + 1);
      current[replace] = page;
    }
    printf(1, "Reference %d: FAULT\n", page);
    print_frames(current, count);
  }
  return faults;
}

static void
print_table_line(char *name, int frames, int faults, int hits)
{
  int hit_percent = (hits * 100) / REF_LEN;
  int fault_percent = (faults * 100) / REF_LEN;

  printf(1, "%s frames=%d faults=%d hits=%d hit_ratio=%d%% fault_ratio=%d%%\n",
         name, frames, faults, hits, hit_percent, fault_percent);
}

int
main(void)
{
  int frame_count;

  printf(1, "Reference string: ");
  for(frame_count = 0; frame_count < REF_LEN; frame_count++)
    printf(1, "%d ", refs[frame_count]);
  printf(1, "\n\n");

  printf(1, "FIFO with 3 frames\n");
  printf(1, "Total faults: %d\n", fifo_faults(3));
  printf(1, "\nLRU with 3 frames\n");
  printf(1, "Total faults: %d\n", lru_faults(3));
  printf(1, "\nOptimal with 3 frames\n");
  printf(1, "Total faults: %d\n\n", optimal_faults(3));

  printf(1, "Comparison table\n");
  for(frame_count = 3; frame_count <= 5; frame_count++){
    int fifo_fault = fifo_faults(frame_count);
    int lru_fault = lru_faults(frame_count);
    int optimal_fault = optimal_faults(frame_count);
    int fifo_hits = REF_LEN - fifo_fault;
    int lru_hits = REF_LEN - lru_fault;
    int optimal_hits = REF_LEN - optimal_fault;

    print_table_line("FIFO", frame_count, fifo_fault, fifo_hits);
    print_table_line("LRU", frame_count, lru_fault, lru_hits);
    print_table_line("Optimal", frame_count, optimal_fault, optimal_hits);
    printf(1, "\n");
  }

  printf(1, "Best algorithm for this reference string: Optimal with 3 frames (9 page faults)\n");
  exit();
}
