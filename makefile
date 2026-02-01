TARGET=xdisk_server
OBJS=xdisk_server.o xfile_server_task.o
CPPFLAGS=-I../xcom -L../xcom -std=c++11	
LIBS=-lxcom
$(TARGET):$(OBJS)
	g++ $+ -o $@ $(LIBS) $(CPPFLAGS)
clean:
	rm -rf $(TARGET)
	rm -rf $(OBJS)