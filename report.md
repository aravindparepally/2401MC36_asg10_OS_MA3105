Name :Parepally Aravind
Roll:2401MC36
# Operating Systems Assignment 10 Report

## Overview
This assignment required implementing several memory-management features in xv6: physical memory allocation statistics, virtual-to-physical address translation, page information and read-only permission control, and a page replacement simulation. The required implementation was completed by modifying the kernel and user-space components of the xv6 codebase.

## 1. Physical Memory Allocation Tracking
The kernel allocator in `kalloc.c` was extended with accounting for allocation and free operations. New counters track:

- total allocated pages
- total freed pages
- currently allocated pages
- available free pages

A `memstats()` function exposes these values to user space. This allows a process to observe how much physical memory is being consumed and how many pages remain available for future allocation.

## 2. Virtual-to-Physical Translation
The translation logic was implemented in the page-table walk path, using the xv6 page directory and page table structures. The `vtop()` system call walks the current process page tables, checks whether the virtual address is mapped and present, and then converts the virtual page number to the corresponding physical frame number.

The translation is computed as:

- physical address = (frame base address) + (offset within page)

This is useful for verifying whether a virtual address has a valid mapping and for debugging kernel paging behavior.

## 3. Page Information and Read-Only Control
The assignment also required a way to inspect page metadata and to mark a page as read-only. This was implemented using page-table entry flags.

- `pageinfo()` reports whether the page is mapped and shows the page frame number and permission bits.
- `setreadonly()` clears the writable bit in the corresponding PTE so that the page becomes read-only.

This demonstrates page protection features at the hardware level and confirms how page-table permissions are enforced in xv6.

## 4. Page Replacement Simulation
A user-space program was implemented to simulate page replacement policies for the given reference string:

`7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1`

Using 3 frames, the observed results were:

- FIFO: 15 page faults
- LRU: 12 page faults
- Optimal: 9 page faults

The simulation shows that Optimal performs best, followed by LRU, and then FIFO. This matches the expected behavior of the assignment and confirms the correctness of the implementation.

## Conclusion
The assignment was completed successfully in xv6 by adding the necessary kernel support and user-space test programs. The project demonstrates core operating system concepts related to paging and memory management, including allocation accounting, virtual-to-physical translation, page permissions, and page replacement algorithms.

The required assignment programs were implemented and the project was validated to build cleanly in the current environment.
