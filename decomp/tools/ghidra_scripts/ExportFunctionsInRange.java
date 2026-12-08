import java.io.File;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.address.AddressRangeIterator;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

public class ExportFunctionsInRange extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 3) {
            throw new IllegalArgumentException("Usage: ExportFunctionsInRange.java <start> <end> <output-path>");
        }
        Address start = toAddr(args[0].replaceFirst("^0[xX]", ""));
        Address end = toAddr(args[1].replaceFirst("^0[xX]", ""));
        File output = new File(args[2]).getAbsoluteFile();
        File parent = output.getParentFile();
        if (parent != null && !parent.isDirectory() && !parent.mkdirs()) {
            throw new IllegalStateException("Could not create output directory: " + parent);
        }
        try (PrintWriter writer = new PrintWriter(output, StandardCharsets.UTF_8)) {
            FunctionIterator functions = currentProgram.getFunctionManager().getFunctions(true);
            while (functions.hasNext()) {
                Function function = functions.next();
                Address entry = function.getEntryPoint();
                if (entry.compareTo(start) < 0 || entry.compareTo(end) >= 0) continue;
                AddressRangeIterator bodyRanges = function.getBody().getAddressRanges();
                while (bodyRanges.hasNext()) {
                    AddressRange range = bodyRanges.next();
                    writer.printf("%s\t%s\t%s\t%s%n", entry, function.getName(),
                        range.getMinAddress(), range.getMaxAddress());
                }
            }
        }
        println("Wrote function ranges: " + output);
    }
}
