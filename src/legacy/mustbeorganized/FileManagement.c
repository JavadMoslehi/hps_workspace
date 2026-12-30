#include <mustbeorganized/FileManagement.h>

/*
Standard Input/Output Functions
	//-------------------------------------------------------------------------------------------------------------------------------
	Predefined Types and Values - FILE, EOF, NULL and size_t
		1. FILE is a datatype which holds information about an openned file.
		2. EOF is a value returned to indicate end-of-file (though is not used exclusively for that purpose)
		and is required by ANSI C to be a negative integral constant expression and is traditionally set to -1.
		3. NULL is set to the value of the null pointer constant 0
		4. BUFSIZ is an integer constant which specifies an "appropriate" size for file I/O buffers.
		5. size_t is an unsigned integral type which is large enough to hold any value returned by sizeof
	//-------------------------------------------------------------------------------------------------------------------------------
	Preopened File Streams - stdin, stdout, and stderr
		FILE *stdin
			stdin is associated with a user's standard input stream.
		FILE *stdout
			stdin is associated with an output stream used for normal program output.
		FILE *stderr
			stdin is associated with an output stream used for error messages.
	//-------------------------------------------------------------------------------------------------------------------------------
	Open File - fopen and freopen
		FILE *fopen(const char *path, const char *mode)
			1. fopen opens the file designated by the character string path and associates it with a stream. The mode string should
			begin with one of the following sequences:
				r - open an existing file for reading, starting at the beginning of the file. In other words, "r" mode is only for
				opening an existing file for reading and if there is no file, it can not be openned. Also it is obvious that if file
				exists, reading file start from at the begining of the file,
				
				w - truncate an existing file to zero length or create a text file for writing, starting at the beginning of the
				file. In other words "w" mode is only for opening an existing file for writing and if there is no file, it can not
				be openned. Also it is obvious that if file	exists, at first file will be truncate therefore writting file start
				from at the begining of the file.
				
				a - open or create for writing at end of text file. In other words "a" mode is for opening an existing file for
				reading and writting (at the end of the file), and if there is no file, at firts file will be created therefore it
				will be read and written by program(at the end of the file). Also it is obvious that if file exists, reading or writting
				file start from at the end of the file,
				
				r+ - open an existing file for reading and writing, starting at the beginning of the file. In other words, "r+" mode
				is only for opening an existing file for reading and writting (at the beginning of the file) and if there is no file,
				it can not be opened. Also it is obvious that if file exists, reading or writting file start from at the begining of
				the file.
				
				w+ - truncate an existing file to zero length or create a text file for reading and writing, starting at the
				beginning of the file. In other words, "w+" mode is only for opening an existing file for reading and writting (at
				the beginig of the file) and if there is no file, it will be created therefore it will be written by program.	Also
				it is obvious that if file	exists, at first file will be truncate therefore writting file start from at the begining
				of the file.
				
				a+ - open for reading and writing at end of file or create for reading and writing. In other words "a+" mode is for
				opening an existing file for reading and writting (at the end of the file), and if there is no file, at firts file
				will be created therefore it will be read and written by program(at the end of the file). Also it is obvious that if
				file exists, reading or writting file start from at the end of the file,
				
			2. The mode string may include a b as either the second or third character to indicate a binary file.
			3. The mode string may also contain other characters after the above modes, which are used in an implementation-defined
			manner.
			4. If a file is opened for update (the + mode), an output operation may not be followed by an input operation without
			flushing the buffer (fflush())) or repositioning (fseek(), fsetpos, rewind), and an input operation may not be followed
			by an output operation without flushing the buffer or repositioning unless the input operation has reached end-of-file.
			5. If fopen succeeds, a FILE pointer is returned. Otherwise, NULL is returned and errno is set.
		FILE *freopen(const char *pathname, const char *mode, FILE *stream)
			1. freopen behaves exactly like fopen except that it associates the newly opened file with stream rather than creating a new stream.
			2. freopen is primarily used to associate a new file with one of the standard text streams (stdin, stdout, or stderr).
	//-------------------------------------------------------------------------------------------------------------------------------
	Close File - fclose
		int fclose(FILE *stream)
			1. fclose causes any buffered output to be written (possibly using fflush) and then closes the stream.
			2. Subsequent attempts to use stream in any routine other than freopen will result in errors.
			3. If the operation succeeds, fclose returns 0. Otherwise, EOF is returned and errno is set.
	//-------------------------------------------------------------------------------------------------------------------------------
	Check or Clear File Status - feof, ferror and clearerr
		int feof(FILE *stream)
			1. feof checks the end-of-file indicator for stream and returns non-zero if it is set.
			2. Note that even if the last character in a file has been read, an end-of-file condition does not exist until a request
			is made to read the character after the last character.
		int ferror(FILE *stream)
			ferror checks the error indicator for stream and returns non-zero if it is set.
		void clearerr(FILE *stream)
			1. clearerr clears the end-of-file and error indicators for stream.
			2. Once an end-of-file or error indicator has been set, it is not reset until clearerr is called (with the exception
			that file repositioning functions clear the end-of-file indicator.)
	//-------------------------------------------------------------------------------------------------------------------------------
*/
int fileManagement_open(char* inputStringOfFileName, char* inputStringOfMode) {
    
    return 0;
}
