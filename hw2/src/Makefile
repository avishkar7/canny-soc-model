# Makefile (05/08/17, RD)

NAME	= EngPlaza

all:	$(NAME)001.jpg \
	$(NAME)001_edges.jpg

clean:
	rm -f $(NAME)[0-9][0-9][0-9].bmp
	rm -f $(NAME)[0-9][0-9][0-9].pgm
	rm -f $(NAME)[0-9][0-9][0-9].jpg
	rm -f $(NAME)[0-9][0-9][0-9]_edges.pgm
	rm -f $(NAME)[0-9][0-9][0-9]_edges.jpg

$(NAME)001.bmp: $(NAME).mov
	/opt/pkg/ffmpeg/bin/ffmpeg -i $(NAME).mov -r 2/1 $(NAME)%03d.bmp

$(NAME)001.pgm: $(NAME)001.bmp
	set -e;	\
	for f in $(NAME)[0-9][0-9][0-9].bmp; do \
	bmptopnm $$f | ppmtopgm >`basename $$f .bmp`.pgm; \
	done

$(NAME)001.jpg: $(NAME)001.pgm
	set -e; \
	for f in $(NAME)[0-9][0-9][0-9].pgm; do \
	pgmtoppm rgb:ff/ff/ff $$f | ppmtojpeg > `basename $$f .pgm`.jpg; \
	done

$(NAME)001_edges.pgm: $(NAME)001.pgm
	(cd ../Canny_SpecC; ./CannyA5_ref)
	cp ../Canny_SpecC/$(NAME)[0-9][0-9][0-9]_edges.pgm .

$(NAME)001_edges.jpg: $(NAME)001_edges.pgm
	set -e; \
	for f in $(NAME)[0-9][0-9][0-9]_edges.pgm; do \
	pgmtoppm rgb:ff/ff/ff $$f | ppmtojpeg > `basename $$f .pgm`.jpg; \
	done

