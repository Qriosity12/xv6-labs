#include "types.h"
#include "riscv.h"
#include "param.h"
#include "defs.h"
#include "date.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;


  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}


#ifdef LAB_PGTBL
int
sys_pgaccess(void)
{
  uint64 start, buf;
  int len;
  struct proc *p = myproc();

  if(argaddr(0, &start) < 0 || argint(1, &len) < 0 || argaddr(2, &buf) < 0)
    return -1;

  // 检查参数有效性
  if(len <= 0 || len > 32) // 假设最多检查32页
    return -1;

  // 检查用户内存范围
  if(start >= MAXVA || start + len * PGSIZE >= MAXVA)
    return -1;

  unsigned int bitmap = 0;
  for(int i = 0; i < len; i++) {
    uint64 va = start + i * PGSIZE;
    pte_t *pte = walk(p->pagetable, va, 0);
    if(pte == 0 || (*pte & PTE_V) == 0) // 页不存在
      continue;
      
    if(*pte & PTE_A) {
      bitmap |= (1 << i);
      *pte &= ~PTE_A; // 清除访问位
    }
  }

  if(copyout(p->pagetable, buf, (char*)&bitmap, sizeof(bitmap)) < 0)
    return -1;

  return 0;
}
#endif

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

