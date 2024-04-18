using System.Runtime.InteropServices;

namespace BInjector;

public class NativeMethods
{
    [DllImport("Injector.dll", EntryPoint = "Inject", CallingConvention = CallingConvention.Cdecl)]
    public static extern void Inject(string name);
}