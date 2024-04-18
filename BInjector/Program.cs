// See https://aka.ms/new-console-template for more information

using System.Diagnostics;
using System.Runtime.InteropServices;
using BInjector;
using NativeFileDialogSharp;



var um = new UpdaterManager("https://keytale.cloud/files/launcher/lcupdate.txt", "BELLO", "LIMBONIA", "lcupdate.zip", "Injector.exe");
var update = await um.CheckUpdate();
if (update)
{
    await um.DownloadUpdate();
}


var process = Process.GetProcessesByName("LimbusCompany");
if (process.Length >= 1)
{
    while (Process.GetProcessesByName("LimbusCompany").Length != 0)
    {
        Console.Clear();
        Console.WriteLine("Found the game open, please close it...");
        await Task.Delay(1000);
    }
}



var dllPath = Path.GetFullPath(um.GetSaveFolder() + "\\" + "Limbonia.dll");


if (!File.Exists(dllPath))
{
    Console.WriteLine($"Failed to find dll at path: {dllPath}");
    await Task.Delay(2000);
    Environment.Exit(0);
}


if (!File.Exists(um.GetSaveFolder() + "\\cfg.txt"))
{
    Console.WriteLine("Find your LimbusCompany.exe usually on C:\\Program Files\\Steam\\common\\LimbusCompany\\LimbusCompany.exe");

    var fileDialog = Dialog.FileOpen("exe", "C:\\");

    if (!fileDialog.Path.Contains("LimbusCompany.exe"))
    {
        Console.WriteLine("Wrong Executable...");
        await Task.Delay(5000);
        Environment.Exit(-1);
    }
    File.WriteAllText(um.GetSaveFolder() + "\\cfg.txt", fileDialog.Path);
    um.RunApplication(fileDialog.Path);
    await Task.Delay(5000);
    NativeMethods.Inject(dllPath);
    return;
}
um.RunApplication(File.ReadAllText(um.GetSaveFolder() + "\\cfg.txt"));
await Task.Delay(5000);
NativeMethods.Inject(dllPath);






