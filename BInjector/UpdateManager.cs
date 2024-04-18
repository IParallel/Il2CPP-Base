using System.Diagnostics;
using System.IO.Compression;

namespace BInjector;

public class UpdaterManager
{
    private HttpClient _httpClient;
    private string _UpdateUrl;
    private string _DownloadUrl;
    private string _DownloadPath = Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData);
    private string _folderName;
    private string _productName;
    private string _zipName;
    private string _appName;
    public string Url { get { return _UpdateUrl; } set { _UpdateUrl = value; } }
    public UpdaterManager(string updateUrl, string folderName, string productName, string zipName, string appName)
    {
        _httpClient = new HttpClient();
        _UpdateUrl = updateUrl;
        _folderName = folderName;
        _productName = productName;
        _zipName = zipName;
        _appName = appName;
    }

    public async Task<bool> CheckUpdate()
    {
        EnsureDownloadFolder();

        var data = await _httpClient.GetStringAsync(_UpdateUrl);
        if (string.IsNullOrEmpty(data))
            return false;

        string[] result = data.Split(';');
        var version = result[0];
        var url = result[1];
        if (string.IsNullOrEmpty(url))
        {
            Console.WriteLine("Please wait for an update!");
            await Task.Delay(5000);
            Environment.Exit(0);
        }
        if (string.IsNullOrEmpty(version))
            return false;

        var versionFile = GetSaveFolder() + "/version";
        int currentVersion = File.Exists(versionFile) ? int.Parse(File.ReadAllText(versionFile)) : 0;

        if (currentVersion < int.Parse(version))
        {
            Console.WriteLine("New update found want to download? Y or N:");
            var response = Console.ReadLine();
            if (response == null)
                return false;

            if (response.ToUpper() == "N")
                return false;

            _DownloadUrl = url;
            File.WriteAllText(versionFile, version);
            return true;
        }

        return false;
    }

    private void EnsureDownloadFolder()
    {
        var fullPath = GetSaveFolder();

        if (!Directory.Exists(fullPath))
        {
            Directory.CreateDirectory(fullPath);
        }
    }

    public string GetSaveFolder()
    {
        return _DownloadPath + "\\" + _folderName + "\\" + _productName;
    }


    public async Task DownloadUpdate()
    {
        EnsureDownloadFolder();

        if (string.IsNullOrEmpty(_DownloadUrl)) return;
        Console.Clear();
        Console.WriteLine("Downloading...");
        var file = await _httpClient.GetStreamAsync(_DownloadUrl);
        if (file == null) return;
        using (var memoryStream = new MemoryStream())
        {
            file.CopyTo(memoryStream);
            var fullPath = GetSaveFolder();
            File.WriteAllBytes(fullPath + "\\" + _zipName, memoryStream.ToArray());
            ZipFile.ExtractToDirectory(fullPath + "\\" + _zipName, fullPath, true);

            if (File.Exists(fullPath + "\\" + _zipName))
            {
                File.Delete(fullPath + "\\" + _zipName);
            }
            Console.Clear();
            Console.WriteLine("Download Complete.");
        }
    }

    public async Task DownloadFile(string url, string output)
    {
        using (var fileStream = await _httpClient.GetStreamAsync(url))
        {
            if (fileStream == null) return;

            using (var memoryStream = new MemoryStream())
            {
                fileStream.CopyTo(memoryStream);
                File.WriteAllBytes(output, memoryStream.ToArray());
            }
        }

    }


    public void RunApplication(string fileName)
    {
        EnsureDownloadFolder();
        var process = new ProcessStartInfo();
        process.FileName = fileName;
        Console.Clear();
        Console.WriteLine("Executing...");
        Process.Start(process);
    }

    public async Task RunApplication()
    {
        try
        {
            EnsureDownloadFolder();
            var process = new ProcessStartInfo();
            process.FileName = GetSaveFolder() + "\\" + _appName;
            process.WorkingDirectory = GetSaveFolder();
            Console.WriteLine("Executing...");
            await Task.Delay(2000);
            Process.Start(process);
            Environment.Exit(0);
        }
        catch (Exception e)
        {
            Console.WriteLine(e.ToString());
            if (File.Exists(GetSaveFolder() + "\\" + _zipName))
            {
                File.Delete(GetSaveFolder() + "\\" + _zipName);
            }
            if (File.Exists(GetSaveFolder() + "\\version"))
                File.Delete(GetSaveFolder() + "\\version");
            await Task.Delay(5000);
            Environment.Exit(-1);
        }

    }

}