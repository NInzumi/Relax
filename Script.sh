
# remove CSI
perl -pe 's/\x1b\[[0-9;?]*[ -\/]*[@-~]//g' "$1" > "$2"
# remove OSC
perl -0777 -pe '[s/\x1b\\][\\s\\S]*?(?:\x07|\x1b\\)//g' "$2"
