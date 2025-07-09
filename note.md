--parse_complete_cmd
echo hello > out.txt
→ args = [echo, hello], output_file = out.txt

pipe
echo hello | grep h | wc -l
→ t_pipeline with 3 linked "t_command"

command