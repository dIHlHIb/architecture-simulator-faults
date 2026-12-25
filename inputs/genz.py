"""Run at the root of GenZ-LLM-Analyzer. Import only the model builders."""
import csv
import sys
import tempfile
import types
from pathlib import Path

package = types.ModuleType('GenZ')
package.__path__ = [str(Path('GenZ').resolve())]
sys.modules['GenZ'] = package
from GenZ.Models import get_language_model as g

name = "deepseek-ai/deepseek-moe-16b-base"
c = g.get_configs(name)
print('experts, selected, dense width, routed width, shared count, shared width',
      c.num_experts, c.expert_top_k, c.intermediate_size, c.moe_intermediate_size,
      c.n_shared_experts, c.shared_expert_intermediate_size)
with tempfile.TemporaryDirectory() as tmp:
    for build, kw in [(g.create_full_prefill_model, dict(input_sequence_length=128)),
                      (g.create_full_chunked_model, dict(prefill_kv_sizes=[(0,128)], decode_kv_sizes=[]))]:
        filename = build(name=name, data_path=tmp, **kw)
        print(build.__name__)
        with (Path(tmp) / 'model' / filename).open() as f:
            for row in csv.reader(f):
                if 'down' in row[0].lower() or 'repeat' in row[0].lower():
                    print(*row[:4])
