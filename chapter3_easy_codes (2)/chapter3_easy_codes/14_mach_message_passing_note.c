/*
   Topic: Mach Message Passing (book example)

   IMPORTANT:
   The uploaded source is only a partial example. It uses Mach-specific
   functions and assumes that client/server ports already exist.
   Therefore, it is not a complete standalone program and cannot be
   compiled as a normal Linux/Ubuntu program.

   Basic idea:
   1. Client prepares a message.
   2. Client sends it using mach_msg().
   3. Server waits for and receives the message using mach_msg().

   This file is an explanation note, not a runnable C program.
*/