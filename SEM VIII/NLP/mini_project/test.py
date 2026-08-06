import torch
import evaluate
from datasets import load_dataset
from transformers import AutoTokenizer, AutoModelForSeq2SeqLM

MODEL_PATH = "./nmt_model"

MAX_LENGTH = 128
TEST_SAMPLES = 200


def get_device() -> torch.device:
    """Return best available device."""
    if torch.backends.mps.is_available():
        return torch.device("mps")

    return torch.device("cpu")


def load_model():
    """Load trained model."""

    device = get_device()

    print(f"Using device: {device}")

    tokenizer = AutoTokenizer.from_pretrained(MODEL_PATH)
    model = AutoModelForSeq2SeqLM.from_pretrained(MODEL_PATH).to(device)

    model.eval()

    return tokenizer, model, device


@torch.no_grad()
def translate(
    text: str,
    tokenizer,
    model,
    device,
) -> str:
    """Translate English to French."""

    inputs = tokenizer(
        text,
        return_tensors="pt",
        truncation=True,
        max_length=MAX_LENGTH,
    ).to(device)

    outputs = model.generate(
        **inputs,
        max_length=MAX_LENGTH,
        num_beams=2,
        do_sample=False,
        early_stopping=True,
    )

    return tokenizer.decode(
        outputs[0],
        skip_special_tokens=True,
    )


def manual_test(
    tokenizer,
    model,
    device,
):
    """Run sample translations."""

    print("\nMachine Translation:\n")

    test_sentences = [
        "Machine learning is fascinating.",
        "I love artificial intelligence.",
        "This book is very interesting.",
        "The weather is nice today.",
    ]

    for sentence in test_sentences:
        prediction = translate(
            sentence,
            tokenizer,
            model,
            device,
        )

        print(f"EN: {sentence}")

        print(f"FR: {prediction}\n")


@torch.no_grad()
def evaluate_bleu(
    tokenizer,
    model,
    device,
):
    """Calculate BLEU score."""

    print("\nCalculating BLEU Score...")

    dataset = load_dataset(
        "opus_books",
        "en-fr",
        split=f"train[:{TEST_SAMPLES}]",
    )

    predictions = []

    references = []

    for sample in dataset:
        en_text = sample["translation"]["en"]

        fr_text = sample["translation"]["fr"]

        pred = translate(
            en_text,
            tokenizer,
            model,
            device,
        )

        predictions.append(pred)

        references.append([fr_text])

    bleu = evaluate.load("sacrebleu")

    result = bleu.compute(
        predictions=predictions,
        references=references,
    )

    print(f"BLEU Score: {result['score']:.2f}")

    return result


def main():
    tokenizer, model, device = load_model()

    manual_test(
        tokenizer,
        model,
        device,
    )

    evaluate_bleu(
        tokenizer,
        model,
        device,
    )


if __name__ == "__main__":
    main()
