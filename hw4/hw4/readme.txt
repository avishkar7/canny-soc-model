Ran /opt/pkg/ffmpeg/bin/ffmpeg -i EngPlaza.mov to view the fps. This is to judge the start time and length of the video frame extraction. 


/opt/pkg/ffmpeg/bin/ffmpeg -ss 00 -t 04 -i EngPlaza.mov -r 30 frame%03d.png
00 is the start time want to use the "Henry Samueli School of Engineering" text on the building. EH building also has sharp edges.
04 is the end time. 
Clip is 9 seconds long so 4 seconds made sense to cut the clip off at. 
30 "ratio" or fps, extracted 30 frames from the 4 seconds clip.

csh command for turning first 5 frames from set of 24 frames captured since 120 were captured in total. 
cd /users/ugrad/akawadga/eecs222/hw4/video
foreach i (001 002 003 004 005)
    mv frame${i}.png EngPlaza${i}.png
end
Renaming for the rest of sets.
foreach group (0 1 2 3 4)
    foreach offset (0 1 2 3)
        @ src_n = $group * 24 + $offset + 1
        @ dst_n = $group * 4 + $offset + 1

        set src = `printf "frame%03d.png" $src_n`
        set dst = `printf "EngPlaza%03d.png" $dst_n`

        if (-e "$src" && ! -e "$dst") mv "$src" "$dst"
    end
end

pngtopnm EngPlaza001.png | ppmtopgm > EngPlaza001.pgm
For looping through all pngs.
foreach i (`seq -f "%03g" 1 20`)
    pngtopnm "EngPlaza${i}.png" | ppmtopgm > "EngPlaza${i}.pgm"
end

g++ canny.cpp -pedantic -O2 -o canny
[akawadga@crystalcove hw4]$ ./canny
Segmentation fault (core dumped)

