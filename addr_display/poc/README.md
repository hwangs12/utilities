## DISPLAYING IPv4 and IPv6 AFTER getaddrinfo from SOCKET API

### Why am I doing this?

> JUST FOR FUN. There's a built-in function already. Just curious how it's done and this is a good way to get some understanding of how endianness works. `inet_ntop` already does the job i'm trying to do 


### I want these functions I create to be reusable later. To do that, I need my object files to be packed into an archive
Example
```ar rcs libutils.a math.o string.o net.o``` 
