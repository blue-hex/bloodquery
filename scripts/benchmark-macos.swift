// Run with swift scripts/benchmark-macos.swift /path/to/BloodQuery.app
import Foundation
import CoreGraphics

guard CommandLine.arguments.count == 2 else { fatalError("Pass a BloodQuery.app path") }
let binary = URL(fileURLWithPath: CommandLine.arguments[1])
    .appendingPathComponent("Contents/MacOS/BloodQuery")
func hasWindow(_ pid: Int32) -> Bool {
    let windows = CGWindowListCopyWindowInfo([.optionOnScreenOnly, .excludeDesktopElements],
                                             kCGNullWindowID) as? [[String: Any]] ?? []
    return windows.contains {
        ($0[kCGWindowOwnerPID as String] as? Int32) == pid &&
        ($0[kCGWindowLayer as String] as? Int) == 0 &&
        (($0[kCGWindowBounds as String] as? [String: Double])?["Width"] ?? 0) > 400
    }
}

func measure() throws -> (Double, Double) {
    let app = Process()
    app.executableURL = binary
    let start = DispatchTime.now().uptimeNanoseconds
    try app.run()
    defer {
        if app.isRunning { app.terminate() }
        app.waitUntilExit()
    }
    while !hasWindow(app.processIdentifier) {
        if !app.isRunning || DispatchTime.now().uptimeNanoseconds - start > 10_000_000_000 {
            throw NSError(domain: "No visible BloodQuery window within ten seconds", code: 1)
        }
        usleep(2000)
    }
    let elapsed = Double(DispatchTime.now().uptimeNanoseconds - start) / 1e6
    sleep(2)
    var info = proc_taskinfo()
    let size = Int32(MemoryLayout.size(ofValue: info))
    guard app.isRunning, hasWindow(app.processIdentifier),
          proc_pidinfo(app.processIdentifier, PROC_PIDTASKINFO, 0, &info, size) == size
    else { throw NSError(domain: "Could not sample visible app", code: 2) }
    return (elapsed, Double(info.pti_resident_size) / 1048576)
}
_ = try measure() // Warm caches.
print("run,window_ms,rss_mib")
for run in 1...11 {
    let (ms, rss) = try measure()
    print(String(format: "%d,%.2f,%.2f", locale: Locale(identifier: "en_US_POSIX"), run, ms, rss))
}
