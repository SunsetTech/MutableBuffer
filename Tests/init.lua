local MutableBuffer = require"MutableBuffer"

local Test = require"Moonrise.Test"

return Test.Series(
	"MutableBuffer", {
		Test.Passes(
			"Write and read back", function(Output)
				local TestString = "Hello World!"
				local Buffer = MutableBuffer.New()
				Buffer:Write(TestString)
				local Contents = Buffer:Read()
				Output:AddLine("Wrote: ".. TestString ..", Read: ".. Contents)
				return Contents == TestString
			end
		),
		Test.Passes(
			"Substring read", function(Output)
				local TestString = "Hello World!"
				local Buffer = MutableBuffer.New()
				Buffer:Write(TestString)
				local Contents = Buffer:Read(1,5)
				Output:AddLine("Wrote: ".. TestString ..", Read: ".. Contents)
				return Contents == TestString:sub(1,5)
			end
		),
		Test.Passes(
			"Offset write", function(Output)
				local TestString = "Hello World!"
				local TargetString = "Haplo World!"
				local Buffer = MutableBuffer.New()
				Buffer:Write(TestString)
				Buffer:Write("ap", 2)
				local Contents = Buffer:Read()
				Output:AddLine("Read: ".. Contents)
				return Contents == TargetString
			end
		);
		Test.Passes(
			"Read past end", function(Output)
				local TestString = "a"
				local TestBuffer = MutableBuffer.New()
				TestBuffer:Write(TestString)
				local Contents = TestBuffer:Read(1,2)
				Output:AddLine("Read: ".. Contents ..", Length: ".. tostring(#Contents))
				return Contents == "a"
			end
		)
	}
)
