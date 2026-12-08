//1 read in sequence as inputseq
//2 put first/nex instruction from inputseq into buffer
//3 check wether repeating the buffer gives the desired barcode
//3.1 to check wether a generated barcode is complient with the original
//get length of inputseq -> L
//create testsequence by repeating buffer L//len(buffer)+1 -times (keep ? as ?) -> testseq
//compare testseq and inputseq element by element
//3.1.1 for ? in testseq check wether all elements in inputseq which are N away
//with N = len(buffer) are the same or ?
//4 if they are complient add number of instr. to global instr. counter
//else jump to 2
