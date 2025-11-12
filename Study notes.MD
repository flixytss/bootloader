*Memory management*

Memory management is a critical part of any operative system
providing a quick way for programs to allocate and free
memory, This being the major responsibility of the kernel.

**The physical address space**

The physical address space is a direct memory address to access
the real memory location in RAM. The addresses used in this
space are a bit patterns for identify a memory location
on the address bus.

For example:    ***0x32B81223***

**Virtual address space**

The advent of ***MMUS*** (Memory Management Units) allows virtual
addresses to be used. A virtual address can be map to any physical
address, It is posible to give a space to each running program.
So the memory starts at 0x0000 0000.

**Memory translation system**

In the x86 platform, There are two ways to map virtual memory, Each way use a very
different system to manage memory mapping

***1. Segmentation***

Segmentation is not commonly avaible in mainstream system except for the x86.
The Segmentation involve separating each area of memory for a process into unit,
This is handled by the segment register:
CS, DS, SS, FS, GS (CodeSegment, DataSegment, StackSegment, The rest are ExtraSegments)

***2. Paging***

