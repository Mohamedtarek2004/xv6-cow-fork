# xv6 Copy-on-Write Fork Project

## Project Overview
This project implements Copy-on-Write (COW) fork in xv6.

The original xv6 fork copies all parent memory pages immediately to the child process. This is expensive and wasteful, especially when the child process calls exec soon after fork.

Our implementation improves fork by allowing the parent and child to share physical memory pages after fork. Pages are marked as read-only and tagged with a COW flag. A real copy is only created when one process attempts to write to a shared page.

## Main Features
- Modified fork behavior using Copy-on-Write.
- Added PTE_COW flag to identify COW pages.
- Added reference counting for physical pages.
- Added cow_handler to handle write page faults.
- Modified trap handling for store page faults.
- Updated copyout to correctly handle COW pages.
- Added cowtest to verify correctness.

## Modified Files
- kernel/riscv.h
- kernel/vm.c
- kernel/kalloc.c
- kernel/trap.c
- user/cowtest.c
- Makefile

## How to Run
make clean
make qemu

Inside xv6:
cowtest

## Expected Output
COW test started
child before write = A
child after write  = B
parent after child write = A
COW test passed

## Result
The child writes to its own private copy, while the parent keeps the original value. This proves that Copy-on-Write preserves process isolation while avoiding unnecessary memory copying.

## Version Control
This project uses Git for version control. Team members can clone the repository, pull updates, commit changes, and push their work to the shared GitHub repository.
